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
PURPOSE: (Wrap Trick DataRecordGroup functionality into a more convenient
          and easier to use set of functions.)

PROGRAMMERS:
  (((Gary Turner) (OSR) (Apr 2016) (Antares) (Move from CEV to CML)))
***********************************************************************/

#ifndef CML_TRICK_LOGGING_HH
#define CML_TRICK_LOGGING_HH

#include <algorithm>
#include<list>

#include "trick/DataRecordGroup.hh"
#include "trick/exec_proto.h"
#include "cml/models/utilities/cml_message/include/cml_message.hh"

class TrickLogging {
  public:
    std::list<Trick::DataRecordGroup *> group_list;

    TrickLogging() = default;
    TrickLogging (const TrickLogging&) = delete;
    TrickLogging & operator = (const TrickLogging&) = delete;

    /***************************************************************************/
    // Add a data record group to the group list
    /***************************************************************************/
    void add_to_list(Trick::DataRecordGroup * add_me) {
      if (add_me == nullptr) {
        CMLMessage::error (
          __FILE__, __LINE__, "TrickLogging::SetupError\n",
          "The intended data record group to add is NULL."
          "\nPlease specify a valid data record group.\n");
        return;
      }
      group_list.push_back(add_me);
    }

    /***************************************************************************/
    // Change the log cycle of a specified data record group
    // NOTE
    // - change will not go into effect until the end of the current cycle (see
    //   RUN_group1_set_cycle_offstep)
    // - To put the change into effect immediately, follow this up with a call
    //   to log_now() (see RUN_group1_set_cycle_offstep_with_reset)
    /***************************************************************************/
    void set_cycle(double cycle) {
      std::for_each(group_list.begin(), group_list.end(),
        [cycle](Trick::DataRecordGroup* group){group->set_cycle(cycle);});
    }
    /***************************************************************************/
    void set_cycle( double cycle, const char * name) {
      Trick::DataRecordGroup * group = get_group(name);
      if (group != nullptr) {
        group->set_cycle( cycle);
      }
    }
    /***************************************************************************/
    void set_cycle( double cycle, const std::string & name) {
      Trick::DataRecordGroup * group = get_group(name);
      if (group != nullptr) {
        group->set_cycle( cycle);
      }
    }

    /***************************************************************************/
    // Change the log cycle of all the data record groups in the list
    // NOTE
    // - change will not go into effect until the end of the current cycle (see
    //   RUN_group1_set_cycle_offstep)
    // - To put the change into effect immediately, follow this up with a call
    //   to log_now() (see RUN_group1_set_cycle_offstep_with_reset)
    /***************************************************************************/

    /***************************************************************************/
    // Fire off all logging for all data record groups at instant the function
    // is called.
    // NOTE
    // -- This will also reset the logging cycle if the cycle was updated between
    //    time steps
    /***************************************************************************/
    void log_now() {
      for (Trick::DataRecordGroup * group:group_list) {
        log_now( *group);
      }
    }
    /***************************************************************************/
    void log_now( const char * name) {
      Trick::DataRecordGroup * group = get_group(name);
      if (group != nullptr) {
        log_now( *group);
      }
    }
    /***************************************************************************/
    void log_now( const std::string & name) {
      Trick::DataRecordGroup * group = get_group(name);
      if (group != nullptr) {
        log_now( *group);
      }
    }
    /***************************************************************************/
    void log_now (Trick::DataRecordGroup & drg) {
      const Trick::DR_Freq freq_prev = drg.freq;
      if (freq_prev != Trick::DR_Freq::DR_Always) {
        drg.set_freq(Trick::DR_Freq::DR_Always);
      }
      if (drg.record) {
        drg.data_record(exec_get_sim_time());
      }
      else {
        drg.enable();
        drg.data_record(exec_get_sim_time());
        drg.write_data(true);
        drg.disable();
      }
      if (freq_prev != Trick::DR_Freq::DR_Always) {
        drg.set_freq(freq_prev);
      }
    }


    /***************************************************************************
    Log everything "now" and reset the next log time to be the next multiple
    of the latest cycle time referenced from t=0.
    e.g.
    - if cycle-time = 1 and this is called at 3.4:
      - create a new log "now" (at t=3.4) if the group is active
      - next-log query will be scheduled to be at the next multiple of 1.0,
        i.e. t=4.0. 
      - subsequent logs will be at +1.0 intervals, i.e. 5.0, 6.0, etc.
      - If the group is active at t=4.0, a new log will be
        created then. Otherwise, it will just move on to t=5.0, ...

    Circumvents having to wait for the previously scheduled 'next-log-time'
    to be reached.

    data_record() will do the resetting of the log cycle, whether or not the
    dr_group is enabled
    ***************************************************************************/

    /***************************************************************************/
    void reset_next_call_time(Trick::DataRecordGroup & drg) {
      // data_record() function works only on DR_Always
      // Temporarily change frequency to DR_Always, then change back
      const Trick::DR_Freq freq_prev = drg.freq;
      if (freq_prev != Trick::DR_Freq::DR_Always) {
        drg.set_freq(Trick::DR_Freq::DR_Always);
      }
      drg.data_record(exec_get_sim_time());

      // Reset frequency if needed
      if (freq_prev != Trick::DR_Freq::DR_Always) {
        drg.set_freq(freq_prev);
      }
    }

    void reset_next_call_time() {
      for (Trick::DataRecordGroup * group:group_list) {
        reset_next_call_time( *group);
      }
    }

    /***************************************************************************/
    // Disable all data record groups
    /***************************************************************************/
    void disable_all() {
      for (Trick::DataRecordGroup * group:group_list) {
        disable(*group);
      }
    }
    /***************************************************************************/
    void disable( const char * name) {
      Trick::DataRecordGroup * group = get_group(name);
      if (group != nullptr) {
        disable(*group);
      }
    }
    /***************************************************************************/
    void disable( const std::string & name) {
      Trick::DataRecordGroup * group = get_group(name);
      if (group != nullptr) {
        disable(*group);
      }
    }
    /***************************************************************************/
    void disable( Trick::DataRecordGroup & group) {
      group.disable();
      group.write_data(true); // Flushes out the buffer
    }

    /***************************************************************************/
    // Enable all data record groups
    /***************************************************************************/
    void enable_all() {
      for (Trick::DataRecordGroup * group:group_list) {
        group->enable();
      }
    }

    /***************************************************************************/
    // Enable specified data record group
    /***************************************************************************/
    void enable( const char * name) {
      Trick::DataRecordGroup * group = get_group(name);
      if (group != nullptr) {
        group->enable();
      }
    }
    /***************************************************************************/
    void enable( const std::string & name) {
      Trick::DataRecordGroup * group = get_group(name);
      if (group != nullptr) {
        group->enable();
      }
    }

    /***************************************************************************/
    // Returns a pointer to a Trick::DataRecordGroup specified by name
    /***************************************************************************/
    Trick::DataRecordGroup * get_group( const char * name)
    {
      if (name == nullptr) {
        CMLMessage::error ( __FILE__, __LINE__,
          "No name specified for the intended data record group."
          "\nPlease specify a valid data record group name.\n");
        return nullptr;
      }
      return get_group(std::string(name));
    }
    /***************************************************************************/
    Trick::DataRecordGroup * get_group( const std::string & name)
    {
      auto name_matches = [&name] (const auto& group) {return group->group_name == name; };
      auto group = std::find_if(group_list.begin(), group_list.end(), name_matches);
      if (group != group_list.end()) {
        return *group;
      }
      CMLMessage::error( __FILE__,__LINE__,
        "No DataRecordGroup found with name ",name,".\n"
        "Returning nullptr.\n");
      return nullptr;
    }
};
#endif