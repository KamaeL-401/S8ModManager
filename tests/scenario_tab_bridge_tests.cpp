#include "../src/scripting/scenario_tab_bridge.h"
#include <cassert>
#include <algorithm>

void scenario_tab_bridge() {
  using namespace s8::scripting;
  ScenarioTabSnapshot snapshot;
  assert(S8ScenarioTabRead(&snapshot) == 0 && !snapshot.enabled);
  ScenarioTabConfig config;
  std::copy_n(u"User scenarios", 15, config.label);
  assert(invoke_scenario_tab(0, 0, &config, sizeof(config)) < 0);
  config.first_file = 471;
  assert(invoke_scenario_tab(1, 0, &config, sizeof(config)) < 0);
  config.first_file = 300;
  assert(invoke_scenario_tab(1, 0, &config, sizeof(config)) == 0);
  assert(S8ScenarioTabRead(&snapshot) == 0 && snapshot.enabled && snapshot.config.last_file == 470);

  auto revision = snapshot.revision;
  assert(invoke_scenario_tab(1, 2, nullptr, 0) == static_cast<int>(ScenarioTabState::Pending));
  assert(invoke_scenario_tab(2, 0, &config, sizeof(config)) == -8);
  assert(invoke_scenario_tab(2, 1, nullptr, 0) == -8);
  assert(S8ScenarioTabReport(revision, static_cast<int>(ScenarioTabState::Applied)) == 0);
  assert(invoke_scenario_tab(1, 2, nullptr, 0) == static_cast<int>(ScenarioTabState::Applied));
  config.first_file = 400;
  assert(invoke_scenario_tab(1, 0, &config, sizeof(config)) == 0);
  assert(S8ScenarioTabReport(revision, static_cast<int>(ScenarioTabState::Applied)) == -8);
  assert(snapshot.config.first_file == 300); // Previously copied screen state is not overwritten.
  assert(S8ScenarioTabRead(&snapshot) == 0 && snapshot.config.first_file == 400);
  assert(invoke_scenario_tab(1, 1, nullptr, 0) == 0);
  assert(S8ScenarioTabRead(&snapshot) == 0 && !snapshot.enabled);
  assert(S8ScenarioTabReport(snapshot.revision, static_cast<int>(ScenarioTabState::Applied)) == -8);
  assert(S8ScenarioTabReport(snapshot.revision, static_cast<int>(ScenarioTabState::Disabled)) == 0);
  assert(invoke_scenario_tab(2, 0, &config, sizeof(config)) == 0);
  assert(invoke_scenario_tab(1, 1, nullptr, 0) == -8);
  assert(invoke_scenario_tab(2, 1, nullptr, 0) == 0);
  snapshot.version = 2;
  assert(S8ScenarioTabRead(&snapshot) == -1);
  config.label[0] = 0;
  assert(invoke_scenario_tab(3, 0, &config, sizeof(config)) == -1);
}
