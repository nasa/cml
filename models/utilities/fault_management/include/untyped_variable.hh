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

/*############################################################################
PURPOSE:
  (A variable whose type is determined at runtime.)

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Andrew Spencer) (OSR) (June 2015) (CR3333) (Initial version))
   ((Daniel Ghan) (OSR) (October 2021) (Antares) (Refactor)))
############################################################################*/
#ifndef CML_UNTYPED_VARIABLE_HH
#define CML_UNTYPED_VARIABLE_HH

namespace cml {

/*******************************************************************************
UntypedVariableBase
Purpose:(Allows access to a variable's value without knowing its type at compile
         time. This is accomplished by doing something like
           UntypedVariableBase* x = new UntypedVariable<T>;
         where T is a typename, perhaps a template argument.
        )
*******************************************************************************/
class UntypedVariableBase {
  public:
    UntypedVariableBase() = default;
    virtual ~UntypedVariableBase() = default;
    virtual double get_value() = 0;
};


/*******************************************************************************
UntypedVariable
Purpose:(Provides UntypedVariableBase with access to a variable of any type.)
*******************************************************************************/
template<typename T> class UntypedVariable : public UntypedVariableBase {
  public:
    explicit UntypedVariable(T& var) : variable(var) {}
    ~UntypedVariable() override = default;

    double get_value() override { return static_cast<double>(variable); }

    T& variable; /* (--) A variable of any type. */
};

} // namespace cml

#endif
