#include "updater.h"

#include <algorithm>
#include <nlohmann/json.hpp>

namespace s8::updater {
namespace {
constexpr wchar_t repository[] = L"https://api.github.com/repos/KamaeL-401/S8ModManager";
using json = nlohmann::json;

std::expected<json, std::wstring> github_json(const std::wstring &path) {
    auto bytes = http_get(repository + path, 4 << 20);
    if (!bytes)
        return std::unexpected(bytes.error());

    auto data = json::parse(bytes->begin(), bytes->end(), nullptr, false);
    if (data.is_discarded())
        return std::unexpected(L"GitHub 응답을 읽을 수 없습니다.");

    return data;
}

// Page through published releases only. Drafts, ordinary releases and other issues cannot enroll a player.
std::expected<Version, std::wstring> newest_fix(const Version &installed) {
    Version newest = installed;
    constexpr unsigned per_page = 20;

    for (unsigned page = 1;; ++page) {
        auto releases = github_json(L"/releases?per_page=20&page=" + std::to_wstring(page));
        if (!releases)
            return std::unexpected(releases.error());
        if (!releases->is_array())
            return std::unexpected(L"GitHub 릴리스 목록을 읽을 수 없습니다.");

        for (const auto &release : *releases) {
            if (!release.is_object() || release.value("draft", true) || !release.value("prerelease", false))
                continue;

            const auto tag = release.value("tag_name", std::string{});
            if (!tag.starts_with('v'))
                continue;

            auto version = parse_version(std::string_view(tag).substr(1));
            if (version && version->issue == installed.issue && *version > newest)
                newest = *version;
        }

        if (releases->size() < per_page)
            return newest;
    }
}
} // namespace

std::expected<void, std::wstring> select_release_channel(const std::filesystem::path &game, Manifest &catalog,
                                                        ReleaseAssets &assets) {
    if (assets.prerelease || std::ranges::any_of(catalog.mods, [](const ManifestMod &m) { return m.version.issue; }))
        return std::unexpected(L"정규 릴리스에 진단판이 포함되어 있습니다.");

    const auto installed = read_installed(game, catalog);
    const auto manager = std::ranges::find(installed, "s8.manager", &Installed::id);
    if (manager == installed.end() || !manager->version.issue)
        return {};

    auto issue = github_json(L"/issues/" + std::to_wstring(manager->version.issue));
    if (!issue)
        return std::unexpected(issue.error());
    if (!issue->is_object() || issue->contains("pull_request"))
        return std::unexpected(L"진단판의 이슈를 확인할 수 없습니다.");

    const auto state = issue->value("state", std::string{});
    if (state == "closed")
        return {};
    if (state != "open")
        return std::unexpected(L"진단판의 이슈 상태를 확인할 수 없습니다.");

    auto version = newest_fix(manager->version);
    if (!version)
        return std::unexpected(version.error());

    const auto number = version->string();
    const std::wstring tag = L"v" + std::wstring(number.begin(), number.end());
    ReleaseAssets diagnostic;
    auto fixes = fetch_signed_release(std::wstring(repository) + L"/releases/tags/" + tag, diagnostic);
    if (!fixes || !diagnostic.prerelease || diagnostic.tag != tag)
        return std::unexpected(L"서명된 진단 릴리스를 확인할 수 없습니다: " + tag);

    const auto fix_manager = std::ranges::find(fixes->mods, "s8.manager", &ManifestMod::id);
    if (fix_manager == fixes->mods.end() || fix_manager->version != *version)
        return std::unexpected(L"진단판 태그와 매니저 버전이 다릅니다: " + tag);

    // Retain the stable catalog and its download URLs for all unrelated mods.
    for (const auto &mod : fixes->mods) {
        auto regular = std::ranges::find(catalog.mods, mod.id, &ManifestMod::id);
        const auto asset =
            std::ranges::find(diagnostic.assets, mod.asset, &decltype(diagnostic.assets)::value_type::first);
        if (regular == catalog.mods.end() || mod.version.issue != manager->version.issue ||
            asset == diagnostic.assets.end() || std::ranges::any_of(assets.assets, [&](const auto &a) {
                return a.first == mod.asset;
            }))
            return std::unexpected(L"진단판 패키지의 버전 또는 파일 이름을 확인하십시오: " + tag);

        *regular = mod;
        assets.assets.push_back(*asset);
    }

    assets.tag = tag;
    return {};
}
} // namespace s8::updater
