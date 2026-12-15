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
  (Parse the fault injection XML file)

LIBRARY DEPENDENCY:
  ((../src/xml_helper.cc))

PYTHON_MODULE: (cml)

PROGRAMMERS:
  (((Andrew Spencer)  (OSR) (June 2015) (CR3333) (Initial version))
   ((Daniel Ghan) (OSR) (October 2021) (Antares) (Split from fault_arch)))
############################################################################*/


#ifndef CML_XML_HELPER_HH
#define CML_XML_HELPER_HH

#include <libxml/parser.h>

namespace cml {

class XmlHelper {
 public:
  static xmlNodePtr xml_find(        xmlNodePtr node, const char* name);
  static xmlNodePtr xml_find_child(  xmlNodePtr node, const char* name);
  static xmlNodePtr xml_find_progeny(xmlNodePtr node, const char* name);
  static const char* xml_find_value( xmlNodePtr node,
                                     const char* name,
                                     bool allow_case = false);
  static bool xml_name_match(        xmlNodePtr node, const char* name);

  static const char * xml_convert_ptr (const void * ptr);
  static const char * xml_convert_ptr (const char * ptr);
  static const char * xml_convert_ptr (const unsigned char * ptr);
};

} // namespace cml

#endif
