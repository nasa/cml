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
   (Define the dynamic mass string.
    The DynamicMassString is the extension of the DynamicMassBody concept.
    It represents a collection of massive bodies from/to which mass may be
    removed/added.)

ASSUMPTIONS AND LIMITATIONS:
   ((Assumption 1: As long as the DynamicMassBody elements are flagged as
                   available, mass will be added removed equally from all
                   elements.)
   )

LIBRARY DEPENDENCIES:
   ((../src/dynamic_mass_string.cc))

PYTHON_MODULE: (cml)

PROGRAMMERS:
   (((Gary Turner) (OSR) (July 2014)
                      (New implementation of dynamic mass for JEOD 2.x))
    ((Gary Turner, Bingquan Wang) (OSR) (January 2018)
                      (Refactor to utilize new CML capabilities))
   )
 ******************************************************************************/

#ifndef CML_DYNAMIC_MASS_STRING_HH
#define CML_DYNAMIC_MASS_STRING_HH

#include "dynamic_mass_body.hh"
#include "dynamic_mass_body_properties.hh"
#include <list>
#include <cstddef>

namespace cml {

class DynamicMassString  : public DynamicMassBodyPropertiesInterface
{
public:
 // NOTE:
 // mass_consumed_step and
 // consumable_mass
 // are provided via inheritance from DynamicMassBodyPropertiesInterface.
 // This interface is shared with DynamicMassBody's dynamic_properties.
 //
 // double mass_consumed_step  (kg)
 //  The mass that has been consumed since last update as a result of connection
 //  to this string exclusively.  Note that this may be different from the sum
 //  of the mass consumption of all bodies to which this string is attached if
 //  those bodies are, in turn, connected to other strings.
 // double consumable_mass  (kg)
 //  The mass remaining to be potentially consumed.  >= 0.

   bool flow_down{false}; /* (--)
       True: deplete body[0] to exhaustion, then body[1] etc.
       False: deplete mass from all bodies equally (default).*/

protected:
   double mass_consumed{0.0};         /* (kg)
      The mass that has been consumed exclusively by demands on this string.*/

   std::list< DynamicMassBody *> body_collection; /* (--)
      The dynamic masses in the string*/
   std::list< DynamicMassBody *> available_bodies; /* (--)
      The dynamic masses in the string in the order in which they will be
      processed.  This changes as bodies exhaust their consumable-mass.*/

private:
   bool string_in_group{false}; /* (--)
      Defaults to false and is switched to true when the string has been
      successfully added to a group.  Bya dding the string to the group,
      all of the masses in the string AT THE TIME THE STRING WAS ADDED TO
      THE GROUP will also be added to the group.*/
public:
   DynamicMassString() = default;
   DynamicMassString (const DynamicMassString&) = delete;
   DynamicMassString& operator = (const DynamicMassString&) = delete;
   void initialize();
   void distribute_mass_consumption();
   void reenable_bodies();
   void add_mass_to_string(DynamicMassBody * new_mass_body);
   void update();

   std::list<DynamicMassBody*> & get_body_collection() {return body_collection;}
   size_t get_body_collection_size() { return body_collection.size(); }

   void set_string_in_group() {string_in_group = true;}
};

} // namespace cml

#endif
