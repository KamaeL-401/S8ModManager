#pragma once
#include <cstdint>

// Copy-only bridge consumed by the scenario generator DLL. No hooks are installed here.
namespace s8::scripting {
  inline constexpr std::uint32_t scenario_tab_bridge_version = 1;

  enum class ScenarioTabState : std::int32_t {
    Pending, Applied, UnsupportedVersion, CodeMismatch, Conflict, Disabled
  };

  struct ScenarioTabConfig {
    std::uint32_t size = sizeof(ScenarioTabConfig), version = scenario_tab_bridge_version;
    std::uint16_t first_file = 300, last_file = 470;
    std::int32_t x = 28, y = 124, width = 248, height = 76, spacing = 80, title_height = 46;
    char16_t label[64]{};
  };

  struct ScenarioTabSnapshot {
    std::uint32_t size = sizeof(ScenarioTabSnapshot), version = scenario_tab_bridge_version;
    std::uint64_t revision = 0;
    std::uint32_t enabled = 0, game_build = 0x69A67ED1;
    ScenarioTabConfig config{};
  };

  static_assert(sizeof(ScenarioTabConfig) == 164);
  static_assert(sizeof(ScenarioTabSnapshot) == 192);
  std::int64_t invoke_scenario_tab(std::uint64_t owner, std::int64_t action, void *data, std::uint32_t bytes);
}

#ifdef S8_SCENARIO_TAB_EXPORTS
#define S8_SCENARIO_TAB_API __declspec(dllexport)
#else
#define S8_SCENARIO_TAB_API
#endif

// Returns 0 on success, -1 for an ABI mismatch. The caller owns the copied snapshot.
extern "C" S8_SCENARIO_TAB_API int S8ScenarioTabRead(s8::scripting::ScenarioTabSnapshot *snapshot);

// A report for a superseded revision is rejected. Reporting never modifies game memory.
extern "C" S8_SCENARIO_TAB_API int S8ScenarioTabReport(std::uint64_t revision, std::int32_t state);
