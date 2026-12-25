#define S8_SCENARIO_TAB_EXPORTS
#include "scenario_tab_bridge.h"
#include <algorithm>
#include <mutex>

namespace {
  std::mutex gate;
  std::uint64_t owner_id = 0;
  s8::scripting::ScenarioTabSnapshot current;
  auto state = s8::scripting::ScenarioTabState::Disabled;

  bool valid(const s8::scripting::ScenarioTabConfig &value) {
    const auto end = std::find(std::begin(value.label), std::end(value.label), u'\0');
    return value.size == sizeof(value) && value.version == s8::scripting::scenario_tab_bridge_version &&
           value.first_file <= value.last_file && end != std::begin(value.label) && end != std::end(value.label) &&
           value.x >= 0 && value.x <= 8192 && value.y >= 0 && value.y <= 8192 &&
           value.width > 0 && value.width <= 4096 && value.height > 0 && value.height <= 4096 &&
           value.spacing >= value.height && value.spacing <= 4096 &&
           value.title_height > 0 && value.title_height <= value.height;
  }
}

std::int64_t s8::scripting::invoke_scenario_tab(std::uint64_t owner, std::int64_t action, void *data,
                                               std::uint32_t bytes) {
  if (!owner)
    return -1;

  std::lock_guard lock(gate);
  if (action == 0) {
    if (!data || bytes != sizeof(ScenarioTabConfig))
      return -1;

    const auto &config = *static_cast<const ScenarioTabConfig *>(data);
    if (!valid(config))
      return -1;
    if (owner_id && owner_id != owner)
      return -8;

    current.config = config;
    current.enabled = 1;
    ++current.revision;
    owner_id = owner;
    state = ScenarioTabState::Pending;

    return 0;
  }

  if (data || bytes || owner_id != owner)
    return -8;

  if (action == 1) {
    current.enabled = 0;
    ++current.revision;
    owner_id = 0;
    state = ScenarioTabState::Pending;

    return 0;
  }

  if (action == 2)
    return static_cast<std::int32_t>(state);

  return -1;
}

int S8ScenarioTabRead(s8::scripting::ScenarioTabSnapshot *snapshot) {
  if (!snapshot || snapshot->size != sizeof(*snapshot) ||
      snapshot->version != s8::scripting::scenario_tab_bridge_version)
    return -1;

  std::lock_guard lock(gate);
  *snapshot = current;
  return 0;
}

int S8ScenarioTabReport(std::uint64_t revision, std::int32_t reported) {
  using s8::scripting::ScenarioTabState;
  if (reported < static_cast<int>(ScenarioTabState::Pending) || reported > static_cast<int>(ScenarioTabState::Disabled))
    return -1;

  std::lock_guard lock(gate);
  if (revision != current.revision ||
      (reported == static_cast<int>(ScenarioTabState::Applied) && !current.enabled) ||
      (reported == static_cast<int>(ScenarioTabState::Disabled) && current.enabled))
    return -8;

  state = static_cast<ScenarioTabState>(reported);
  return 0;
}
