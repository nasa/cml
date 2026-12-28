// Copyright 2026 National Aeronautics and Space Administration
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include "S_source.hh"
#include "trick/CheckPointRestart_c_intf.hh"
#include "trick/realtimesync_proto.h"
#include "trick/external_application_c_intf.h"

/*****************************************************************************
run_*
Purpose: Define the settings for each run.
*****************************************************************************/
extern "C"
void run_1b() {
  verif.manager.trigger_i.comparison_logic = cml::EventTriggerBase::EQ;
  verif.manager.trigger_i.set_reference(1);
}

extern "C"
void run_1c() {
  verif.manager.trigger_i.comparison_logic = cml::EventTriggerBase::NE;
  verif.manager.trigger_i.set_reference(0);
}

extern "C"
void run_1d() {
  verif.manager.trigger_i.comparison_logic = cml::EventTriggerBase::GT;
  verif.manager.trigger_i.set_reference(2);
}

extern "C"
void run_1e() {
  verif.manager.trigger_i.comparison_logic = cml::EventTriggerBase::LT;
  verif.manager.trigger_i.set_reference(0);
}

extern "C"
void run_1f() {
  verif.manager.trigger_i.comparison_logic = cml::EventTriggerBase::GE;
  verif.manager.trigger_i.set_reference(3);
}

extern "C"
void run_1g() {
  verif.manager.trigger_i.comparison_logic = cml::EventTriggerBase::LE;
  verif.manager.trigger_i.set_reference(0);
}

extern "C"
void run_1h() {
  verif.manager.trigger_i.comparison_logic = cml::EventTriggerBase::ABS_EQ;
  verif.manager.trigger_i.set_reference(1);
}

extern "C"
void run_1i() {
  verif.manager.trigger_i.comparison_logic = cml::EventTriggerBase::ABS_GT;
  verif.manager.trigger_i.set_reference(4);
}

extern "C"
void run_1j() {
  verif.manager.trigger_i.comparison_logic = cml::EventTriggerBase::ABS_GE;
  verif.manager.trigger_i.set_reference(4);
}

extern "C"
void run_1k() {
  verif.manager.trigger_i.comparison_logic = cml::EventTriggerBase::ABS_LT;
  verif.manager.trigger_i.set_reference(2);
}

extern "C"
void run_1l() {
  verif.manager.trigger_i.comparison_logic = cml::EventTriggerBase::ABS_LE;
  verif.manager.trigger_i.set_reference(1);
}

extern "C"
void run_1m() {
  verif.manager.trigger_i.comparison_logic = cml::EventTriggerBase::OC;
  verif.manager.trigger_i.set_reference(1);
}

extern "C"
void run_1n() {
  verif.manager.trigger_i.comparison_logic = cml::EventTriggerBase::Change;
  verif.manager.trigger_i.set_reference(1);
}

extern "C"
void run_1o() {
  verif.manager.trigger_i.comparison_logic = cml::EventTriggerBase::Crossing;
  verif.manager.trigger_i.set_reference(1);
}

extern "C"
void run_1p() {
  verif.manager.trigger_i.comparison_logic = cml::EventTriggerBase::MAX_FIRST;
  verif.manager.trigger_i.set_reference(1);
}

extern "C"
void run_1q() {
  verif.manager.trigger_i.comparison_logic = cml::EventTriggerBase::MIN_FIRST;
  verif.manager.trigger_i.set_reference(1);
}

extern "C"
void run_1s() {
  verif.manager.trigger_i.comparison_logic = cml::EventTriggerBase::ABS_MAX_FIRST;
  verif.manager.trigger_i.set_reference(1);
}

extern "C"
void run_1t() {
  verif.manager.trigger_i.comparison_logic = cml::EventTriggerBase::ABS_MIN_FIRST;
  verif.manager.trigger_i.set_reference(1);
}

extern "C"
void run_1u() {
  verif.manager.trigger_i.comparison_logic = cml::EventTriggerBase::MAX_CONDITIONAL_FIRST;
  verif.manager.trigger_i.set_reference(-1);
}

extern "C"
void run_1v() {
  verif.manager.trigger_i.comparison_logic = cml::EventTriggerBase::MIN_CONDITIONAL_FIRST;
  verif.manager.trigger_i.set_reference(1);
}

extern "C"
void run_1w() {
  verif.manager.trigger_i.comparison_logic = cml::EventTriggerBase::ABS_MAX_CONDITIONAL_FIRST;
  verif.manager.trigger_i.set_reference(-1);
}

extern "C"
void run_1x() {
  verif.manager.trigger_i.comparison_logic = cml::EventTriggerBase::ABS_MIN_CONDITIONAL_FIRST;
  verif.manager.trigger_i.set_reference(1);
}

extern "C"
void run_1y() {
  verif.manager.trigger_i.comparison_logic = cml::EventTriggerBase::MAX_LAST;
  verif.manager.trigger_i.set_reference(1);
}

extern "C"
void run_1z() {
  verif.manager.trigger_i.comparison_logic = cml::EventTriggerBase::MIN_LAST;
  verif.manager.trigger_i.set_reference(1);
}

extern "C"
void run_1aa() {
  verif.manager.trigger_i.comparison_logic = cml::EventTriggerBase::ABS_MAX_LAST;
  verif.manager.trigger_i.set_reference(1);
}

extern "C"
void run_1ab() {
  verif.manager.trigger_i.comparison_logic = cml::EventTriggerBase::ABS_MIN_LAST;
  verif.manager.trigger_i.set_reference(1);
}

extern "C"
void run_1ac() {
  verif.manager.trigger_i.comparison_logic = cml::EventTriggerBase::MAX_CONDITIONAL_LAST;
  verif.manager.trigger_i.set_reference(-1);
}

extern "C"
void run_1ad() {
  verif.manager.trigger_i.comparison_logic = cml::EventTriggerBase::MIN_CONDITIONAL_LAST;
  verif.manager.trigger_i.set_reference(1);
}

extern "C"
void run_1ae() {
  verif.manager.trigger_i.comparison_logic = cml::EventTriggerBase::ABS_MAX_CONDITIONAL_LAST;
  verif.manager.trigger_i.set_reference(-1);
}

extern "C"
void run_1af() {
  verif.manager.trigger_i.comparison_logic = cml::EventTriggerBase::ABS_MIN_CONDITIONAL_LAST;
  verif.manager.trigger_i.set_reference(1);
}

extern "C"
void run_1ag() {
  verif.manager.trigger_i.comparison_logic = cml::EventTriggerBase::ABS_EQ;
  verif.manager.trigger_i.set_reference(1);
  verif.manager.trigger_i.direction_limit = cml::EventTriggerBase::Increasing;
}

extern "C"
void run_1ah() {
  verif.manager.trigger_i.comparison_logic = cml::EventTriggerBase::ABS_EQ;
  verif.manager.trigger_i.set_reference(1);
  verif.manager.trigger_i.direction_limit = cml::EventTriggerBase::Decreasing;
}

