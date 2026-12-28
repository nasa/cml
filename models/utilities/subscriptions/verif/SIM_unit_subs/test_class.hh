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
PURPOSE:
  (A derivative class that deliberately fails activation to test
  the response of the base class.)

PROGRAMMERS:
  (((Gary Turner) (OSR) (Sep 2021) (Antares) (initial)))
***********************************************************************/

#ifndef CML_TEST_CLASS_HH
#define CML_TEST_CLASS_HH

#include <iostream>
#include "../../include/subscriptions.hh"

class SubscriptionTestClass : public cml::SubscriptionBase
{
  public:
  using cml::SubscriptionBase::SubscriptionBase;
  SubscriptionTestClass(const SubscriptionTestClass&) = delete;
  SubscriptionTestClass& operator=(const SubscriptionTestClass&) = delete;

  protected:
  void activate() override {
    std::cout << "******** ACTIVATION FAILS ********\n\n";
  }
};
#endif