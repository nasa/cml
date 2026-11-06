# Copyright 2026 National Aeronautics and Space Administration
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

# This makefile is a slightly modified version of JEOD's generic_S_overrides.mk
# provided in ${JEOD_HOME}/bin/jeod. It skips some of the logic for rebuilding
# the Trickified JEOD library as part of the sim build.
#
# This file is intended for internal use by CML unit sims ONLY. CML makes no
# guarantee that this makefile will work properly for external projects.

TRICKIFIED:=1
# Set Trick compilation flags
TRICK_CFLAGS +=  -I${JEOD_HOME}/models
TRICK_CXXFLAGS += -I${JEOD_HOME}/models
TRICK_SFLAGS +=-I${JEOD_HOME}/lib/jeod/JEOD_S_modules
TRICK_SFLAGS +=-I${JEOD_HOME}/lib/jeod

ifdef JEOD_SPICE_DIR
TRICK_CFLAGS += -I${JEOD_SPICE_DIR}/include
TRICK_CXXFLAGS += -I${JEOD_SPICE_DIR}/include
TRICK_USER_LINK_LIBS += ${JEOD_SPICE_DIR}/lib/cspice.a
endif

# Set up build and install directories
JEOD_BUILD_DIR ?= ${JEOD_HOME}/build_${TRICK_HOST_CPU}
JEOD_INSTALL_DIR ?= ${JEOD_HOME}/lib_jeod_${TRICK_HOST_CPU}
DE4XX_DEST:=build/de4xx_lib
DE4XX_SRC:=${JEOD_INSTALL_DIR}/de4xx_lib


#Trickified vars
JEOD_TRICKIFIED := ${JEOD_HOME}/trickified
TRICKIFIED_JEOD_LIB := $(JEOD_TRICKIFIED)/trickified_jeod_${TRICK_HOST_CPU}.o
JEOD_TRICKBUILD_LIB := ${JEOD_INSTALL_DIR}/libjeod.a
TRICKIFIED_JEOD_PYLIB := $(JEOD_TRICKIFIED)/python_${TRICK_HOST_CPU}
TRICKIFIED_EXISTS := 0

#Ensure configuration consistency with spice if previously built trickified
ifeq (${TRICKIFIED},1)
   #Check if build directory already exists
   TRICKIFIED_EXISTS:=$(shell if [ -e ${TRICKIFIED_JEOD_LIB} ]; then echo 1; else echo 0; fi)
   ifeq (${TRICKIFIED_EXISTS},1)
      ifdef JEOD_SPICE_DIR
         ifeq (0, $(shell grep "spice" $(TRICKIFIED_JEOD_LIB) -cs))
            $(error Trickified library was built without spice, but it is linked here.)
         endif
      else
         ifneq (0, $(shell grep "spice" $(TRICKIFIED_JEOD_LIB) -cs))
            $(error Trickified library was built with spice, but it is not linked here.)
         endif
      endif
   endif
endif

#=============================================================================
# Build ephemeris binary files
#=============================================================================

CMAKE_CMD?=cmake

PYTHON_CMD?=python
ifeq (, $(shell which python3))
   ifeq (0, $(shell ${PYTHON_CMD} -V | grep "Python 3." -c))
      $(error "No python version 3 in $(PATH) or specified with PYTHON_CMD variables.")
   endif
else
   PYTHON_CMD:=python3
endif

$(S_MAIN): $(DE4XX_DEST)

$(DE4XX_DEST): $(DE4XX_SRC)
	ln -snf $(DE4XX_SRC) $(DE4XX_DEST);
	cd build;\
	lib_rel_path=`${PYTHON_CMD} -c 'import os.path, sys; print(os.path.relpath("$(DE4XX_SRC)", "."))'`;\
	ln -snf $${lib_rel_path} de4xx_lib

DE4XX_LIB := $(DE4XX_DEST)

# If JEOD_BUILD_TYPE isn't specified, try to deduce from the TRICK_CXXFLAGS variable
# If no option specified and no flags in the TRICK_CXXFLAGS, assume Debug
ifeq (${JEOD_BUILD_TYPE},)
   # Get debug/optimization options. Relatively simple parsing.
   GETDEBUGFLAG:=$(if $(findstring -g, ${TRICK_CXXFLAGS}),1,)
   GETOPTIMMINFLAG:=$(if $(findstring -Os, ${TRICK_CXXFLAGS}),1,)
   GETOPTIMOFFFLAG:=$(if $(findstring -O0, ${TRICK_CXXFLAGS}),1,)
   GETOPTIMLVL1FLAG:=$(if $(findstring -O1, ${TRICK_CXXFLAGS}),1,)
   GETOPTIMLVL2FLAG:=$(if $(findstring -O2, ${TRICK_CXXFLAGS}),1,)
   GETOPTIMLVL3FLAG:=$(if $(findstring -O3, ${TRICK_CXXFLAGS}),1,)
   # Combine -O1, -O2, -O3 into a single "optimized" flag
   GETOPTIMLVLSFLAG:=$(findstring 1, ${GETOPTIMLVL1FLAG} ${GETOPTIMLVL2FLAG} ${GETOPTIMLVL3FLAG})
   ifeq (${GETOPTIMMINFLAG},1)
      JEOD_BUILD_TYPE:=MinSizeRel
   else
      ifeq (${GETDEBUGFLAG},1)
         ifeq (${GETOPTIMLVLSFLAG},1)
            JEOD_BUILD_TYPE:=RelWithDebInfo
         else
            JEOD_BUILD_TYPE:=Debug
         endif
      else
         ifeq (${GETOPTIMLVLSFLAG},1)
            JEOD_BUILD_TYPE:=Release
         else
            JEOD_BUILD_TYPE:=Debug
         endif
      endif
   endif
endif

JEOD_BUILD_EXISTS:=$(shell if [ -e ${JEOD_INSTALL_DIR} ]; then echo 1; else echo 0; fi)
ifeq ($(JEOD_BUILD_EXISTS),1)
JEOD_LIB_WRITEABLE:=$(shell if [ -w ${JEOD_INSTALL_DIR} ]; then echo 1; else echo 0; fi)
else
PARENT_DIR:=$(dir ${JEOD_INSTALL_DIR})
JEOD_LIB_WRITEABLE:=$(shell if [ -w ${PARENT_DIR} ]; then echo 1; else echo 0; fi)
endif

# Process TRICKIFIED option
ifeq ($(TRICKIFIED),1)
  # Find all model header files except those in verif directories,
  # as a sorted, colon-separated list.
  JEOD_INC_DIRS := \
    $(shell \
      find ${JEOD_HOME}/models -name verif -prune -o -name include -print \
      | sort |  tr '\n' ':' | sed 's/\(.*\):/\1 /')
  JEOD_SRC_DIRS := \
    $(shell \
      find ${JEOD_HOME}/models -name verif -prune -o -name src -print \
      | sort |  tr '\n' ':' | sed 's/\(.*\):/\1 /')

  # Make JEOD appear as an external library to trick.
  TRICK_EXT_LIB_DIRS += :$(JEOD_INC_DIRS):$(JEOD_SRC_DIRS)
  TRICK_GTE_EXT += :${JEOD_HOME}/models

  # Make swig look in the trickified directory.
  TRICK_PYTHON_PATH += :$(TRICKIFIED_JEOD_PYLIB)
  TRICK_SWIG_FLAGS += -I$(JEOD_TRICKIFIED)

  # Add the libraries as items to be dynamically linked / loaded.
  TRICK_LDFLAGS += $(TRICKIFIED_JEOD_LIB) $(JEOD_TRICKBUILD_LIB)

ifeq (${TRICKIFIED_EXISTS},0)
   ifeq (${JEOD_LIB_WRITEABLE},1)
     $(DE4XX_SRC): $(JEOD_TRICKBUILD_LIB)

     # Add dependencies for the trickified JEOD and the JEOD library.
     $(SWIG_SRC): $(TRICKIFIED_JEOD_LIB) $(JEOD_TRICKBUILD_LIB)
   else
     $(error Trickified JEOD library doesn't exist and the source directory isn't writeable...)
   endif
else
   ifeq (${JEOD_LIB_WRITEABLE},1)
     # Add dependencies for the trickified JEOD and the JEOD library.
     $(SWIG_SRC): $(TRICKIFIED_JEOD_LIB) $(JEOD_TRICKBUILD_LIB)
   else
     $(info Trickified JEOD library is read-only. Skipping any attempt to update the libs...)
   endif
endif

else # - TRICKIFIED else
  $(DE4XX_SRC):
	@echo "JEOD JPL DE4XX ephemeris Library not built."
	exit -1
endif

# Build the trickified JEOD library and JEOD model library if needed.
$(JEOD_TRICKBUILD_LIB):
	@echo "JEOD Library not built."
	exit -1

$(TRICKIFIED_JEOD_LIB):
	@echo "JEOD Trickified Library not built."
	exit -1
