game::NativePatchGroup ai_governor_employ_patches{};
game::NativePatchGroup ai_governor_schemes_patches{};

bool set_ai_governor_employ(bool enabled) {
  auto &group = ai_governor_employ_patches;
  if (!group.count) {
    if (!enabled)
      return true;
    constexpr auto original = game::native_hex("0F84E4100000");
    constexpr auto replacement = game::native_hex("909090909090");
    const auto address = native_ui_module + 0x145424D;
    if (!game::native_bytes_match(address, original)) {
      group.last_result = platform::windows::CodePatchResult::ExpectedBytesMismatch;
      return false;
    }
    // 1461470 already considers an eligible, unspent non-player governor.
    // Let an empty subordinate pool reach it; keep 1454C97/1454F56 intact.
    if (!game::append_native_patch(group, address, original, replacement))
      return false;
  }
  return game::set_native_patch_group(group, enabled);
}

bool set_ai_governor_schemes(bool enabled) {
  auto &group = ai_governor_schemes_patches;
  if (!group.count) {
    if (!enabled)
      return true;
    constexpr auto city_original = game::native_hex("0F8424010000");
    constexpr auto alienate_original = game::native_hex("0F842F0C0000");
    constexpr auto replacement = game::native_hex("909090909090");
    const auto city_address = native_ui_module + 0x145D442;
    const auto alienate_address = native_ui_module + 0x1456F27;
    if (!game::native_bytes_match(city_address, city_original) ||
        !game::native_bytes_match(alienate_address, alienate_original)) {
      group.last_result = platform::windows::CodePatchResult::ExpectedBytesMismatch;
      return false;
    }
    // The city gate skips four schemes; alienation has its own empty-pool gate.
    // Each original routine retains target selection, costs and actor consumption.
    game::NativePatchGroup patches{};
    if (!game::append_native_patch(patches, city_address, city_original, replacement) ||
        !game::append_native_patch(patches, alienate_address, alienate_original, replacement))
      return false;
    group = patches;
  }
  return game::set_native_patch_group(group, enabled);
}
