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

/*******************************************************************************
PURPOSE:
  (Abstract Table Lookup provides the base class for the
   SimpleTableLookup and the more generic TableLookupSet.
   This is not an abstract class in its true sense because it has no pure
   virtual methods. However, the intent is that it serve that role;
   the class lacks significant components found in its derivatives,
   and instantiations of this class (rather than using its derivatives --
   SimpleTableLookup or TableLookupSet) are going to be very limited in
   their capability.)

LIBRARY DEPENDENCY:
  (../src/abstract_table_lookup.cc)

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Gary Turner) (OSR) (Oct 2017) (New implementation))
  )
*******************************************************************************/

#ifndef CML_ABSTRACT_TABLE_LOOKUP_HH
#define CML_ABSTRACT_TABLE_LOOKUP_HH

#include "cml/models/utilities/table_interp_cpp/include/table_type_defs.hh"
#include "generic_multi_input_table.hh"
#include "table_independent_variable.hh"

// These headers support dynamic allocation:

#include "cml/models/utilities/subscriptions/include/subscriptions.hh"
#include <utility>
#include <cstddef>
#include <vector>
#include <string>

namespace cml {

class AbstractTableLookup : public SubscriptionBase
{
public:
  using TableItem_t = std::pair<GenericMultiInputTable*, bool>;

protected:
  // NOTE - these are vectors of pointers rather than vectors of instances to
  //        support the architecture in which the elements are instantiated by
  //        the user outside and imported into this model.

  std::vector<TableItem_t> tables; /* (--)
       STL vector of pointers to all known tables managed by this class.*/
  std::vector<TableIndependentVariable *> independents; /* (--)
       STL vector of pointers to all known IndependentVariable instances.*/
  DoublePtrVec dependents; /* (--)
       STL vector of pointers to all dependent variables.  These are external
       to the model. */
  std::vector<GenericMultiInputTable *> tables_to_destroy; /* (--)
       STL vector of pointers to all tables that were created by this model.
       Note - tables may be created externally and linked in.  Such an instance
              would be present in the tables vector and not in the
              tables_to_destroy vector.*/
  std::vector<TableIndependentVariable *> independents_to_destroy; /* (--)
       STL vector of pointers to all independents created by this model.
       Note - independents may be created externally and linked in.  Such an
              instance would be present in the independents vector and not in
              the independents_to_destroy vector.*/

public:
  enum TableType {// not instantiated, used only as an input.
    Generic,      // Straight multi-input table
    GenericSingle,// Straight single-input table
    AngularDeg,   // Dependent data is checked for wrap-around conditions at 360
                  // so interpolation goes to the correct quadrant of the circle
    AngularRad,   // Dependent data is checked for wrap-around conditions at pi
                  // so interpolation goes to the correct quadrant of the circle
    Quaternion,   // table has access to a spherical interpolation algorithm.
    VarDeriv      // table uses the relationship between a variable and its
                  // derivative to fit to a cubic polynomial
  };

  AbstractTableLookup();
  ~AbstractTableLookup() override;
  AbstractTableLookup (const AbstractTableLookup&) = delete;
  AbstractTableLookup& operator = (const AbstractTableLookup&) = delete;

  void initialize() override;
  virtual bool update();

  virtual GenericMultiInputTable * create_table(
                                     double &dependent_variable,
                                     TableType type = Generic);
  virtual GenericMultiInputTable * create_table(
                                     size_t num_vars,
                                     double *variable_0,
                                     ...);
  virtual GenericMultiInputTable * create_table(
                                     const DoublePtrVec & variables,
                                     TableType type = Generic);

  TableIndependentVariable* create_independent_variable(
                         const std::string &name_in,
                         const double &variable_in,
                         const TableIndependentVariable::Continuity continuity =
                                          TableIndependentVariable::Linear);

  bool is_a_dependent_variable( double &variable);

  bool is_table_interp_enabled(const GenericMultiInputTable *tbl) const;
  void enable_table_interp(const GenericMultiInputTable *tbl, bool flag);

protected:
  void verify_and_add_dependent_variable(double *variable_ptr);
  void verify_independent_name(const std::string &name_in);
  virtual TableIndependentVariable* lookup_independent(
                                                 const std::string &var_name);
};

} // namespace cml

#endif
