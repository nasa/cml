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

/*******************************TRICK HEADER******************************
PURPOSE: (A sample set for testing commandable actions)

PROGRAMMERS:
  (((Gary Turner) (OSR) (Feb 2022) (Antares) (verification)))
***********************************************************************/
#ifndef CML_SAMPLE_SET_HH
#define CML_SAMPLE_SET_HH

#include <string>
#include "../../../include/commandable_action_set.hh"
#include "../../../include/commandable_action.hh"

/*****************************************************************************
FswBus
Purpose:
  represents a hypothetical sim-to-FSW data bus, each implementation uses its
  own copy of this bus
*****************************************************************************/
class FswBus
{
 public:
  bool fsw1;
  bool fsw2;
  bool fsw3;
  bool fsw4;

  void reset_values()
  {
     fsw1 = fsw2 = fsw3 = fsw4 = 0;
  }
};

/*****************************************************************************
IndirectCommandableActionSet
Purpose:
  test implementation of CommandableActionSet
*****************************************************************************/
class IndirectCommandableActionSet : public cml::CommandableActionSet
{
 public:
  cml::CommandableAction act1;
  cml::CommandableAction act2;
  cml::CommandableAction act3;
  cml::CommandableAction act4;
  cml::CommandableAction error;

  enum CommandType{
    NoOp = 0,
    ACT1 = 1,
    ACT2 = 2,
    ACT3 = 3,
    ACT4 = 4
  };

  CommandType command_type;

  IndirectCommandableActionSet()
    :
    cml::CommandableActionSet("indirect"),
    act1( "act1", *this),
    act2( *this),
    act3( "act3", *this),
    act4( "act4", *this),
    error("error1", *this),
    command_type( NoOp)
  { }

  ~IndirectCommandableActionSet() override = default;

  IndirectCommandableActionSet(const IndirectCommandableActionSet&) = delete;
  IndirectCommandableActionSet& operator=(const IndirectCommandableActionSet&) = delete;

  void generate_fsw_command() override
  {
    if      (current_commandable == &act1) command_type = ACT1;
    else if (current_commandable == &act2) command_type = ACT2;
    else if (current_commandable == &act3) command_type = ACT3;
    else if (current_commandable == &act4) command_type = ACT4;
    else {
      generate_fsw_command_safety_net();
      command_type = NoOp;
    }
  }
};

/*****************************************************************************
DirectCommandableActionSet
Purpose:
  test implementation of CommandableActionSet
*****************************************************************************/
class DirectCommandableActionSet : public cml::CommandableActionSet
{
 protected:
  FswBus & fsw_bus;
 public:
  cml::CommandableAction act1;
  cml::CommandableAction act2;
  cml::CommandableAction act3;
  cml::CommandableAction act4;
  cml::CommandableAction error;

  DirectCommandableActionSet(FswBus & bus)
    :
    cml::CommandableActionSet(),
    fsw_bus(bus),
    act1( "act1", *this),
    act2( *this),
    act3( "act3", *this),
    act4( "act4", *this),
    error("error2", *this)
  { }

  ~DirectCommandableActionSet() override = default;

  DirectCommandableActionSet(const DirectCommandableActionSet&) = delete;
  DirectCommandableActionSet& operator=(const DirectCommandableActionSet&) = delete;

  void generate_fsw_command() override
  {
    if      (current_commandable == &act1) fsw_bus.fsw1 = true;
    else if (current_commandable == &act2) fsw_bus.fsw2 = true;
    else if (current_commandable == &act3) fsw_bus.fsw3 = true;
    else if (current_commandable == &act4) fsw_bus.fsw4 = true;
    else generate_fsw_command_safety_net();
    flag_command_processed();
  }
};
#endif
