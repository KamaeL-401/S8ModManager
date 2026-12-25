#include "updater.h"

#include <windows.h>

#include <nlohmann/json.hpp>

#include <algorithm>
#include <charconv>
#include <fstream>
#include <set>

namespace s8::updater {
namespace {

using json = nlohmann::json;

std::wstring widen(const std::string &text) {
    if (text.empty())
        return {};

    const int size = MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0);
    std::wstring wide(static_cast<std::size_t>(size), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), wide.data(), size);

    return wide;
}

// Our ids are short ASCII names; anything else must not become a folder name.
bool safe_id(const std::string &id) {
    return !id.empty() && id.size() <= 64 && std::ranges::all_of(id, [](char c) {
        return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '.' || c == '-' || c == '_';
    }) && id.find("..") == std::string::npos;
}

std::optional<json> read_json(const std::filesystem::path &file) {
    std::ifstream in(file, std::ios::binary);
    if (!in)
        return std::nullopt;

    auto value = json::parse(in, nullptr, false);
    if (value.is_discarded())
        return std::nullopt;

    return value;
}

} // namespace

std::optional<Version> parse_version(std::string_view text) {
    return parse_package_version(text);
}

std::string to_string(const Version &version) { return version.string(); }

std::expected<Manifest, std::wstring> parse_manifest(std::span<const std::uint8_t> bytes) {
    const auto value = json::parse(bytes.begin(), bytes.end(), nullptr, false);
    if (value.is_discarded() || !value.is_object() || value.value("format", 0) != 1 || !value.contains("mods") ||
        !value["mods"].is_array())
        return std::unexpected(std::wstring(L"목록 파일 형식이 다릅니다."));

    Manifest manifest;
    manifest.notice = widen(value.value("notice", std::string{}));
    std::set<std::string> seen;

    for (const auto &item : value["mods"]) {
        ManifestMod mod;
        mod.id = item.value("id", std::string{});
        const auto version = parse_version(item.value("version", std::string{}));
        mod.asset = item.value("asset", std::string{});
        mod.sha256 = item.value("sha256", std::string{});
        if (!safe_id(mod.id) || !version || mod.asset.empty() || mod.sha256.size() != 64 || !seen.insert(mod.id).second)
            return std::unexpected(L"목록 파일의 모드 항목이 잘못되었습니다: " + widen(mod.id));

        mod.version = *version;
        mod.name = widen(item.value("name", mod.id));
        mod.api = item.value("apiVersion", 0);
        mod.size = item.value("size", std::uint64_t{0});
        mod.summary = widen(item.value("summary", std::string{}));
        if (item.contains("remove") && item["remove"].is_array())
            for (const auto &path : item["remove"])
                if (path.is_string())
                    mod.remove.push_back(path.get<std::string>());
        if (item.contains("requires") && item["requires"].is_array())
            for (const auto &id : item["requires"])
                if (id.is_string() && safe_id(id.get<std::string>()))
                    mod.needs.push_back(id.get<std::string>());
        manifest.mods.push_back(std::move(mod));
    }

    return manifest;
}

std::expected<ReleaseAssets, std::wstring> parse_release(std::span<const std::uint8_t> bytes) {
    const auto value = json::parse(bytes.begin(), bytes.end(), nullptr, false);
    if (value.is_discarded() || !value.is_object() || !value.contains("assets"))
        return std::unexpected(std::wstring(L"릴리스 응답 형식이 다릅니다."));

    ReleaseAssets release;
    release.prerelease = value.value("prerelease", false);
    release.tag = widen(value.value("tag_name", std::string{}));

    for (const auto &asset : value["assets"]) {
        const auto name = asset.value("name", std::string{});
        const auto url = widen(asset.value("browser_download_url", std::string{}));
        if (name == "manifest.json")
            release.manifest_url = url;
        else if (name == "manifest.json.sig")
            release.signature_url = url;
        else
            release.assets.emplace_back(name, url);
    }

    if (release.manifest_url.empty() || release.signature_url.empty())
        return std::unexpected(L"릴리스에 목록 파일이 없습니다: " + release.tag);

    return release;
}

std::vector<Installed> read_installed(const std::filesystem::path &game, const Manifest &manifest) {
    std::vector<Installed> installed;
    for (const auto &mod : manifest.mods) {
        const auto value = read_json(game / L"scripts" / L"mods" / widen(mod.id) / L"mod.json");
        if (!value || !value->is_object() || value->value("id", std::string{}) != mod.id)
            continue;

        const auto version = parse_version(value->value("version", std::string{}));
        if (version)
            installed.push_back({mod.id, *version, value->value("apiVersion", 0)});
    }

    return installed;
}

bool wants_update(const ManifestMod &mod, const Installed &have) {
    return mod.version > have.version || (mod.version == have.version && mod.api != have.api);
}

std::vector<Offer> choose_offers(const Manifest &manifest, const std::vector<Installed> &installed,
                                 const std::vector<std::pair<std::string, std::string>> &skipped) {
    const auto find_installed = [&](const std::string &id) {
        return std::ranges::find(installed, id, &Installed::id);
    };

    const auto manager = find_installed("s8.manager");
    if (manager == installed.end()) {
        log(L"매니저 mod.json 을 읽지 못해 업데이트를 확인하지 않습니다.");
        return {};
    }

    const auto release_manager = std::ranges::find(manifest.mods, std::string("s8.manager"), &ManifestMod::id);
    const bool manager_newer = release_manager != manifest.mods.end() && release_manager->version > manager->version;
    const int api = manager_newer ? release_manager->api : manager->api;

    std::vector<Offer> offers;
    for (const auto &mod : manifest.mods) {
        const auto have = find_installed(mod.id);
        if (have == installed.end() || !wants_update(mod, *have))
            continue;

        if (mod.api != api) {
            log(L"규약이 맞지 않아 넘김: " + widen(mod.id) + L" 규약 " + std::to_wstring(mod.api));
            continue;
        }

        offers.push_back({mod, have->version});
    }

    // A mod we have (or are about to update) may require one that is not installed yet, such as
    // a data package split off from it. Install those too, before the mods that need them.
    std::vector<Offer> missing;
    const auto add_missing = [&](const std::string &id) {
        const auto found = std::ranges::find(manifest.mods, id, &ManifestMod::id);
        if (found == manifest.mods.end() || find_installed(id) != installed.end() || found->api != api ||
            std::ranges::any_of(missing, [&](const Offer &offer) { return offer.mod.id == id; }))
            return;
        missing.push_back({*found, Version{}});
    };

    for (const auto &mod : manifest.mods)
        if (find_installed(mod.id) != installed.end())
            std::ranges::for_each(mod.needs, add_missing);
    offers.insert(offers.begin(), missing.begin(), missing.end());

    // A manager that raises the API must come with every installed mod of ours rebuilt for it;
    // otherwise those mods would stop loading after the update.
    if (manager_newer && release_manager->api != manager->api) {
        for (const auto &have : installed) {
            if (have.id == "s8.manager")
                continue;
            const bool covered = std::ranges::any_of(offers, [&](const Offer &offer) {
                return offer.mod.id == have.id;
            });
            if (!covered && have.api != api) {
                log(L"규약이 오르는 매니저인데 " + widen(have.id) + L" 새 판이 없어 이번 릴리스를 받지 않습니다.");
                return {};
            }
        }

        return offers; // taken together; skipping one is not offered
    }

    std::erase_if(offers, [&](const Offer &offer) {
        return std::ranges::any_of(skipped, [&](const auto &entry) {
            return entry.first == offer.mod.id && entry.second == to_string(offer.mod.version);
        });
    });
    return offers;
}

State read_state(const std::filesystem::path &game) {
    State state;
    const auto value = read_json(game / L"scripts" / L"update" / L"state.json");
    if (!value || !value->is_object())
        return state;

    state.enabled = value->value("enabled", true);
    if (value->contains("skipped") && (*value)["skipped"].is_object())
        for (const auto &[id, version] : (*value)["skipped"].items())
            if (version.is_string())
                state.skipped.emplace_back(id, version.get<std::string>());
    return state;
}

void write_state(const std::filesystem::path &game, const State &state) {
    json value = json::object();
    value["enabled"] = state.enabled;
    value["skipped"] = json::object();
    for (const auto &[id, version] : state.skipped)
        value["skipped"][id] = version;

    const auto folder = game / L"scripts" / L"update";
    std::error_code error;
    std::filesystem::create_directories(folder, error);
    std::ofstream(folder / L"state.json", std::ios::binary | std::ios::trunc) << value.dump(2);
}

} // namespace s8::updater
