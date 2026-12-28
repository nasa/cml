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
PURPOSE: (
     Provides a table-lookup-set when the data is presented in a
     transpose  presentation.  The format assumed for data presentation
     by the table-interpolation model is variable-by-variable:
         {var1(x_1), var1(x_2), var1(x_3), ...,
          var2(x_1), var2(x_2), var2(x_3), ...,
          var3(x_1), var3(x_2), var3(x_3), ...}
     This format easily supports multi-variable interpolation.
     However, in the case of only one independent variable, the data may
     often be presented line-by-line based on the value of the independent
     variable:
       {{var1(x_1), var2(x_1), var3(x_1), ...}
        {var1(x_2), var2(x_2), var3(x_2), ...}
        {var1(x_3), var2(x_3), var3(x_3), ...}}

     This class supports data presented in the latter format.  The data
     may be subdivided into as many tables as necessary or desired.)

LIBRARY DEPENDENCY:
   ((../src/table_lookup__transpose_data.cc))

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Gary Turner) (OSR) (Nov 2017) (Antares) (initial)))
**********************************************************************/
#ifndef CML_TABLE_LOOKUP__TRANSPOSE_DATA_HH
#define CML_TABLE_LOOKUP__TRANSPOSE_DATA_HH

#include <string>
#include <cstddef>
#include <vector>
#include <list>

#include "cml/models/utilities/table_interp_cpp/include/table_independent_variable.hh"
#include "generic_multi_input_table.hh"
#include "table_lookup_set.hh"
#include "abstract_table_lookup.hh"
#include "table_type_defs.hh"

namespace cml {

/*****************************************************************************
TableLookupTransposeDataSet_TableConfig
Purpose:( Provides configuration information for an instance of a table that
          will hold a subset of the data from the incoming data file.)
Assumptions: ((Data for this table is contiguous within each line of the
               specified data.)
             ((Data for this table is found at the same indices on every
               line of the specified data.)
             )
*****************************************************************************/
class TableLookupTransposeDataSet_TableConfig
{
 friend class TableLookupTransposeDataSet;
 public:
  using DoubleVecList = std::list<DoubleVec>;

  std::string name; /* (--) Name of this table-configuration.*/
  bool block_independent_addition{false}; /* (--)
    When used to configure the specific data-set, the corresponding Table
    (table_ptr) will by default be added to the table-manager
    (TableLookupTransposeDataSet). This flag blocks this addition.
    This is used when the configured table is only to be used indirectly.
    Default: false. */
  size_t index_low{0}; /* (--)
    First index in the data file containing contiguous data for this table.
    If the data is not contiguous, specify indices as a vector. */
  size_t index_high{0}; /* (--)
    Last index in the data file containing contiguous data for this table.
    If the data is not contiguous, specify indices as a vector. */
  std::vector<size_t> indices; /* (--)
     Set of indices in the data file containing data for this table.
     Used when data is not contiguous and cannot be specified by a range
     [index_low,index_high].
     If this vector is empty, model will use index_low, index_high.
     If this vector is non-empty, model will ignore index_low, index_high. */

  GenericMultiInputTable * table_ptr{nullptr}; /* (--) pointer to this model's
                            data-table.  May be left NULL, in which case a
                            table will be created on-the-fly. */
  DoublePtrVec  dependent_variables; /* (--) STL-vector containing pointers
                            to the dependent variables; these variables will
                            be populated by the table found at table_ptr.  Used
                            only if the table is being constructed on-the-fly.*/
  AbstractTableLookup::TableType table_type{AbstractTableLookup::Generic};/* (--) Type of table to be created if
                            creating a table on-the-fly. Otherwise, this is
                            unused.  Default: Generic.*/
  TableIndependentVariable::LookupMethod lookup_method{ TableIndependentVariable::Interp}; /* (--) Type of lookup
                            method to be used by the associated independent
                            variable.*/
 private:
  DoubleVec  data_scratch;  /* (--) STL-vector containing the data for
                            the variables represented by this table.  This is a
                            temporary storage location, available for
                            constructing the data vector from the
                            transpose data before being sent to table_ptr for
                            permanent storage.*/
  size_t num_variables{0};  /* (count) number of variables in the associated table.*/
  size_t total_num_lines{0};/* (count) number of lines of data coming in. Set by call
                          from
                          TableLookupTransposeDataSet::process_transpose_data()*/

 public:
  TableLookupTransposeDataSet_TableConfig() = default;
  virtual ~TableLookupTransposeDataSet_TableConfig() = default;

 private: // called from TableLookupTransposeDataSet
  void initialize(size_t num_lines);
  void check_indices();
  void parse_line( size_t line_num,
                   const DoubleVec & data_line);
  void populate_table();

  // Using default copy-constructor
};


/*****************************************************************************
TableLookupTransposeDataSet
Purpose:(A TableLookup that populates and holds a set of data populated by
         data presented in a transposed format.)
*****************************************************************************/
class TableLookupTransposeDataSet : public TableLookupSet
{
 public:
  using DoubleVecList = std::list<DoubleVec>;

  std::vector<TableLookupTransposeDataSet_TableConfig> table_config; /* (--)
              A set of table-configurations; these are used to extract the data
              from the consolidated data set for loading onto each instance of
              GenericMultiInputTable used by this manager.*/
  const double * independent_var{nullptr}; /* (--)
              A pointer to the variable used as the independent-variable.
              Used only if the TableIndependentVariable is being created
              on-the-fly.*/
  TableIndependentVariable::Continuity indep_continuity{TableIndependentVariable::Linear}; /* (--)
              Indicates how the edges of the independent data are to be treated.
              Used only if the TableIndependentVariable is being created
              on-the-fly.*/

  bool populate_independent_from_file{false}; /* (--)
              Flag indicating that the data for the independent variable is
              also found in the data file.*/
  size_t indep_index{0}; /* (--)
              The index of the data for the independent variable.
              Used only if populate_independent_from_file is true */
 private:
  size_t min_length{0};     /* (count) number of variables on the shortest line in
                          the data set.*/
  size_t min_length_line{0};/* (count) line number of the shortest line.*/
  bool data_processed{false}; /* (--) flag indicating that the process_data method
                               has executed and the tables been populated.*/

 public:
  TableLookupTransposeDataSet() = default;
  ~TableLookupTransposeDataSet() override = default;
  TableLookupTransposeDataSet ( const TableLookupTransposeDataSet&) = delete;
  TableLookupTransposeDataSet& operator = ( const TableLookupTransposeDataSet&) = delete;

  bool process_data( const std::string & filename,
                     size_t terminate_on_line = 100000);
  bool process_data( const DoubleVecList & data_file);
  bool convert_txt_to_list_vec( const std::string & filename,
                                DoubleVecList & data_list,
                                size_t terminate_on_line = 100000);
  TableLookupTransposeDataSet_TableConfig * get_config( const char * name_in);
  TableLookupTransposeDataSet_TableConfig * get_config( const std::string & name_in);
  void add_config( TableLookupTransposeDataSet_TableConfig & new_config)
    {  table_config.push_back(new_config);}
  bool remove_config( TableLookupTransposeDataSet_TableConfig & config_remove);
 private:
  void check_independent();
};

} // namespace cml

#endif
