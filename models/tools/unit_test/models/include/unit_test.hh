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

/*********************************** TRICK HEADER **************************
PURPOSE:    (To provide a Trick-friendly unit-test framework)
REFERENCES: (../models-C by Jason Arnold)

LIBRARY DEPENDENCY: (
   (../src/unit_test.cc)
   )

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Jason Arnold) (Titan) (Jul 2005))
   ((Gary Turner) (OSR) (Oct 2016)
    (transition from char*, malloc, free, sprintf, etc. to use STL strings,
    vectors, and lists))
   ((Bingquan Wang) (OSR) (Jan 2018) (Migrated to FSL))
  )
***************************************************************************/
#ifndef CML_UNIT_TEST_HH
#define CML_UNIT_TEST_HH

#include <list>
#include <vector>
#include <string>

namespace cml {

/*****************************************************************************
SweepSet
Purpose:(Collection of data necessary for sweeping through a data set)
*****************************************************************************/
class SweepSet {
 protected:
  double & variable;     /* (--) reference to the variable being set. */
  double start{0.0};     /* (--) start value of the sweep.  */
  double end{0.0};       /* (--) end value of the sweep (inclusive). */
  double increment{0.0}; /* (--) variable increment on each data point. */
  double value{start};   /* (--) the value to be assigned to "variable" */
  double epsilon{0.0};   /* (--)
      the threshold for determining whether the sweep has reached "end". */
 public:
  SweepSet( double & variable_out,
            double start_in,
            double end_in,
            double incr_in);
  SweepSet(const SweepSet &other) = delete;
  SweepSet& operator = (const SweepSet &other) = delete;

  virtual ~SweepSet() = default;
  void initialize() {variable = start;}
  bool increment_sweep();
};

/*****************************************************************************
UnitTestFramework
Purpose:(The main unit-test framework)
*****************************************************************************/
class UnitTestFramework {

 public:
  bool enabled{true}; /* (--)
       allows selective engagement of multiple frameworks within a sim. */
  bool cycle_data{false}; /* (--)
       cycle the data set when it reaches the end. */
  std::string vars_file_name ; /* (--)
     filename of file containing list of variable names for data */
  std::string data_file_name ; /* (--)
     filename of file containing white-space delimited data */
  std::string linked_vars_file_name; /* (--)
     filename of file containing two elements per row: a variable name and
     its associated data-file-name. */

 protected:
  bool initialized{false};  /* (--) model has been initialized. */

  bool using_sweeps{false}; /* (--)
         model is using data sweeps (as opposed to a file containing the
         specific data values). */
  bool first_sweep{true}; /* (--) boolean flag for special treatment on the
         first sweep. */
  bool sweeps_complete{false}; /* (--) all variable sweeps are complete. */
  std::list<SweepSet> sweeps; /* (--) list of variables being swept. */

  std::vector<std::string> variables; /* (--) list of variables by name.*/
  std::list<std::string> commands; /* (--) list of parsed commands */
  std::list<std::string> titles; /* (--)
      optional list of titles; titles get printed through cout to give a
      status of where the progress is.  Typically not used. */
  struct LinkedVars {
    std::string variable_name; /* (--) name of the variable. */
    std::string filename;      /* (--) name of the file with associated data*/
  };
  std::list<LinkedVars> linked_variables; /* (--)
      list of variables with their associated filenames.*/

  bool warning_on_sim_end{true}; /* (--)
      flag to indicate whether to drop a warning if the sim overruns the
      available data.  defaults to true.  Set to false once the warning
      has been sent. */
  unsigned int cycle_overruns{0}; /* (--)
      Number of sim-cycles after the data has expired; used to provide
      a buffer before dropping the warning. */

 public:
  unsigned int cycle_overruns_limit{2}; /* (--)
      Drop the warning when cycle_overruns exceeds this value. */

  UnitTestFramework() = default;
  virtual ~UnitTestFramework() = default;
  UnitTestFramework (const UnitTestFramework&) = delete;
  UnitTestFramework & operator = (const UnitTestFramework&) = delete;

  void add_sweep( double & variable,
                  double start,
                  double end,
                  double incr);
  void initialize();
  void update();
 protected:
  void configure_sweeps();
  void configure_file_combinations();
  void configure_from_definition_file();
  void populate_linked_variables();
  void process_linked_variables();
  void populate_variable_names();

  void update_sweeps();
  void update_file();
};

// Interface to make this look like the C-style unit-test framework:
class UNIT_TEST : public UnitTestFramework {};

inline void unit_test_init( UNIT_TEST * data) {data->initialize();}
inline void unit_test( UNIT_TEST * data) {data->update();}
inline void unit_test_dd( UNIT_TEST * data) {(void) data;}
inline void unit_test_shutdown( UNIT_TEST * data) {(void) data;}

} // namespace cml

#endif
