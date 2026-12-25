#include "../src/updater/updater.h"
#include <cassert>
#include <fstream>

using namespace s8::updater;

namespace {
std::string issue_state;
unsigned requests;
constexpr auto tag = L"v1.2.2-fix.22.10";

ManifestMod manager(std::string_view version) {
    ManifestMod mod;
    mod.id = "s8.manager";
    mod.version = parse_version(version).value();
    mod.asset = "manager-" + mod.version.string() + ".zip";
    mod.api = 23;

    return mod;
}
}

namespace s8::updater {
void log(const std::wstring &) {}

std::expected<std::vector<std::uint8_t>, std::wstring> http_get(const std::wstring &url, std::uint64_t) {
    ++requests;
    std::string body;
    if (url.ends_with(L"/issues/22"))
        body = "{\"state\":\"" + issue_state + "\"}";
    else if (url.ends_with(L"/releases?per_page=20&page=1"))
        body = R"([{"tag_name":"v1.2.2-fix.22.10","draft":false,"prerelease":true},
                   {"tag_name":"v1.2.2-fix.22.2","draft":false,"prerelease":true},
                   {"tag_name":"v1.3.0-fix.23.1","draft":false,"prerelease":true},
                   {"tag_name":"v1.3.0-fix.22.1","draft":true,"prerelease":true}])";
    else
        return std::unexpected(L"unexpected request");

    return std::vector<std::uint8_t>(body.begin(), body.end());
}

std::optional<Manifest> fetch_signed_release(const std::wstring &url, ReleaseAssets &assets) {
    assert(url.ends_with(tag));
    assets.tag = tag;
    assets.prerelease = true;
    auto mod = manager("1.2.2-fix.22.10");
    assets.assets.emplace_back(mod.asset, L"https://example.org/fix");

    return Manifest{{mod}};
}
}

void release_channels() {
    const auto installed = manager("1.2.2-fix.22.1");
    assert(installed.version < manager("1.2.2").version);
    assert(installed.version > manager("1.2.1").version);
    assert(!parse_version("1.2.2-fix.0.1") && !parse_version("1.2.2-fix.22.01") &&
           !parse_version("1.2.2-fix.22.1x"));

    auto game = std::filesystem::temp_directory_path() / (L"s8-channel-test-" + std::to_wstring(GetCurrentProcessId()));
    const auto dir = game / "scripts/mods/s8.manager";
    std::filesystem::create_directories(dir);

    auto check = [&](std::string_view have, std::string state, std::string_view regular,
                     std::string_view expected, bool offered) {
        std::ofstream(dir / "mod.json") << R"({"id":"s8.manager","apiVersion":23,"version":")" << have << "\"}";
        issue_state = state;
        requests = 0;
        auto mod = manager(regular);
        ManifestMod other;
        other.id = "s8.pungun";
        other.version = {1, 1, 8};

        Manifest catalog{{mod, other}};
        ReleaseAssets assets;
        assets.assets.emplace_back(mod.asset, L"https://example.org/stable");
        auto selected = select_release_channel(game, catalog, assets);

        if (expected.empty()) {
            assert(!selected);
            return;
        }

        assert(selected && catalog.mods[0].version == *parse_version(expected));
        assert(catalog.mods[1].version == other.version);
        assert((requests == 0) == !parse_version(have)->issue);
        auto offers = choose_offers(catalog, read_installed(game, catalog), {});
        assert(offers.size() == (offered ? 1 : 0));
    };

    check("1.2.1", "", "1.2.1", "1.2.1", false);
    check("1.2.1", "", "1.2.2", "1.2.2", true);
    check("1.2.1", "", "1.2.2-fix.22.1", "", false);
    check("1.2.2-fix.22.1", "open", "1.3.0", "1.2.2-fix.22.10", true);
    check("1.2.2-fix.22.10", "open", "1.3.0", "1.2.2-fix.22.10", false);
    check("1.2.2-fix.22.1", "closed", "1.2.1", "1.2.1", false);
    check("1.2.2-fix.22.1", "closed", "1.2.2", "1.2.2", true);
    check("1.2.2-fix.22.1", "unknown", "1.2.2", "", false);

    // An installed mod that now requires a data package not installed yet: the package is offered
    // first, then the mod's own update. Once installed, an unchanged package is not offered again.
    std::ofstream(dir / "mod.json") << R"({"id":"s8.manager","apiVersion":23,"version":"1.2.17"})";
    const auto pungun = game / "scripts/mods/s8.pungun";
    std::filesystem::create_directories(pungun);
    std::ofstream(pungun / "mod.json") << R"({"id":"s8.pungun","apiVersion":23,"version":"1.1.13"})";
    ManifestMod code = manager("1.1.14"), data = manager("1.0.0");
    code.id = "s8.pungun";
    code.needs = {"s8.pungun-data"};
    data.id = "s8.pungun-data";

    Manifest split{{manager("1.2.17"), code, data}};
    auto offers = choose_offers(split, read_installed(game, split), {});
    assert(offers.size() == 2 && offers[0].mod.id == "s8.pungun-data" && offers[0].installed == Version{} &&
           offers[1].mod.id == "s8.pungun");
    const auto data_dir = game / "scripts/mods/s8.pungun-data";
    std::filesystem::create_directories(data_dir);
    std::ofstream(data_dir / "mod.json") << R"({"id":"s8.pungun-data","apiVersion":23,"version":"1.0.0"})";
    offers = choose_offers(split, read_installed(game, split), {});
    assert(offers.size() == 1 && offers[0].mod.id == "s8.pungun");
    std::filesystem::remove_all(game);
}
