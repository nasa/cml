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
  (Table lookup model)

LIBRARY DEPENDENCY:
  (../src/table_lookup_set.cc)

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Gary Turner) (OSR) (Dec 2015) (New implementation))
   ((Bingquan Wang) (OSR) (Aug 2017) (IVV code cleanup and refactored))
  )
*******************************************************************************/

#ifndef CML_TABLE_LOOKUP_SET_HH
#define CML_TABLE_LOOKUP_SET_HH

#include <cstddef>
#include <string>
#include "abstract_table_lookup.hh"
#include "generic_multi_input_table.hh"
#include "table_independent_variable.hh"

namespace cml {

class TableLookupSet : public AbstractTableLookup
{
public:
  TableLookupSet();
  ~TableLookupSet() override = default;
  TableLookupSet (const TableLookupSet&) = delete;
  TableLookupSet& operator = (const TableLookupSet&) = delete;

  void add_table( GenericMultiInputTable &new_table);
  void add_independent_variable( TableIndependentVariable &var_in);

  void associate_table_and_independent(
                     TableIndependentVariable::LookupMethod lookup_method
                                         = TableIndependentVariable::Interp);
  void associate_table_and_independent(
                     size_t table_ix,
                     TableIndependentVariable::LookupMethod lookup_method
                                         = TableIndependentVariable::Interp);
  void associate_table_and_independent(
                     const std::string  &var_name,
                     TableIndependentVariable::LookupMethod lookup_method
                                         = TableIndependentVariable::Interp);
  void associate_table_and_independent(
                     const std::string  &var_name,
                     size_t table_ix,
                     TableIndependentVariable::LookupMethod lookup_method
                                         = TableIndependentVariable::Interp);
  void associate_table_and_independent(
                     TableIndependentVariable *ind_var,
                     TableIndependentVariable::LookupMethod lookup_method
                                         = TableIndependentVariable::Interp);
  void associate_table_and_independent(
                     TableIndependentVariable *ind_var,
                     size_t table_ix,
                     TableIndependentVariable::LookupMethod lookup_method
                                         = TableIndependentVariable::Interp);
  void associate_table_and_independent(
                     GenericMultiInputTable *table,
                     TableIndependentVariable::LookupMethod lookup_method
                                         = TableIndependentVariable::Interp);
  void associate_table_and_independent(
                     GenericMultiInputTable *table,
                     size_t table_ix,
                     TableIndependentVariable::LookupMethod lookup_method
                                         = TableIndependentVariable::Interp);
  void associate_table_and_independent(
                     GenericMultiInputTable *table,
                     const std::string &var_name,
                     TableIndependentVariable::LookupMethod lookup_method
                                         = TableIndependentVariable::Interp);
  void associate_table_and_independent(
                     GenericMultiInputTable *table,
                     const std::string &var_name,
                     size_t table_ix,
                     TableIndependentVariable::LookupMethod lookup_method
                                         = TableIndependentVariable::Interp);
  void associate_table_and_independent(
                     GenericMultiInputTable *table,
                     TableIndependentVariable *ind_var,
                     TableIndependentVariable::LookupMethod lookup_method
                                         = TableIndependentVariable::Interp);
  void associate_table_and_independent(
                     GenericMultiInputTable *table,
                     TableIndependentVariable *ind_var,
                     size_t table_ix,
                     TableIndependentVariable::LookupMethod lookup_method
                                         = TableIndependentVariable::Interp);
  TableIndependentVariable* lookup_independent(
                                          const std::string &var_name) override;
};

} // namespace cml

#endif
