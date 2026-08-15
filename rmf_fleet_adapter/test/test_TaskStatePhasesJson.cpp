/*
 * Copyright (C) 2026 Open Source Robotics Foundation
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
*/

#include <rmf_utils/catch.hpp>

#include <nlohmann/json.hpp>

#include <task_state_phase.hpp>

#include <string>
#include <vector>

SCENARIO("task-state phases[] keys stay strings when attaching skip_requests")
{
  nlohmann::json phases;
  const uint64_t phase_id = 1;

  // Matches copy_phase_data(): first insertion uses a string key, so `phases`
  // becomes a JSON object rather than an array.
  auto& phase_state = rmf_fleet_adapter::task_state_phase(phases, phase_id);
  phase_state["id"] = phase_id;
  phase_state["category"] = "go_to_place";

  nlohmann::json skip_msg;
  skip_msg["labels"] = std::vector<std::string>{"operator"};

  REQUIRE_NOTHROW(
    [&]
    {
      auto& skip_requests =
        rmf_fleet_adapter::task_state_phase(phases, phase_id)["skip_requests"];
      skip_requests["0"] = skip_msg;
    }());

  CHECK(phases.is_object());
  CHECK(phases.contains(std::to_string(phase_id)));
  CHECK(phases[std::to_string(phase_id)]["skip_requests"]["0"]["labels"][0]
    == "operator");
}

SCENARIO("numeric phases[] index throws after string-key insertion")
{
  nlohmann::json phases;
  const uint64_t phase = 1;
  phases[std::to_string(phase)]["id"] = phase;

  CHECK_THROWS_AS(phases[phase]["skip_requests"], nlohmann::json::type_error);
}
