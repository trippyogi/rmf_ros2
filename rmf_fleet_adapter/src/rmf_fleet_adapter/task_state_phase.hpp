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

#ifndef SRC__RMF_FLEET_ADAPTER__TASK_STATE_PHASE_HPP
#define SRC__RMF_FLEET_ADAPTER__TASK_STATE_PHASE_HPP

#include <nlohmann/json.hpp>

#include <cstdint>
#include <string>

namespace rmf_fleet_adapter {

/// Index a task-state `phases` object by phase id.
///
/// `publish_task_state()` always inserts phase entries with string keys
/// (`std::to_string(id)`). nlohmann::json then treats `phases` as an object,
/// and `operator[]` with an integral argument throws type_error.305.
inline nlohmann::json& task_state_phase(
  nlohmann::json& phases,
  uint64_t phase_id)
{
  return phases[std::to_string(phase_id)];
}

} // namespace rmf_fleet_adapter

#endif // SRC__RMF_FLEET_ADAPTER__TASK_STATE_PHASE_HPP
