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
PURPOSE: (An example of how the buffer might be implemented.)

PROGRAMMERS:
    (
      ((Gary Turner) (OSR) (Sep 2023) (ANTARES) (initial))
    )
**********************************************************************/
#ifndef CML_SAMPLE_CLASS_HH
#define CML_SAMPLE_CLASS_HH

#include "cml/models/utilities/buffers/include/simple_ring_buffer.hh"

struct TestStruc
{
  double x;
  int i;
  TestStruc() : x(1.1), i(1){};
};

struct SampleModel
{
  TestStruc  instance;
  TestStruc  output[10];
  size_t buffer_size;
  cml::SimpleRingBuffer<TestStruc> buffer;
  SampleModel()
    :
    buffer("buffer")
  {
    buffer.max_buffer_size = 10;
  }

  void update()
  {
    // Typically do stuff, populating instance.
    // In this case, these are being populated by the unit-test framework.
    buffer.buffer_data(instance);
    buffer_size = buffer.data.size();
    unsigned int ii = 0;
    for (; ii < buffer_size && ii < 10; ii++) {
      output[ii] = buffer.data[ii];
    }
    for (; ii < 10; ii++) {
      output[ii].x = 0;
      output[ii].i = 0;
    }
  }
};

#endif
