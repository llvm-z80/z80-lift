cmake_minimum_required(VERSION 3.20)
project(z80-lift LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

list(APPEND CMAKE_MODULE_PATH ${PROJECT_SOURCE_DIR}/cmake)

# Without LLVM_DIR, LLVM and clang are built from the llvm-z80 submodule.
if(LLVM_DIR)
  set(bundled OFF)
else()
  set(bundled ON)
endif()
option(Z80LIFT_BUNDLED_LLVM
  "Build LLVM and clang from the llvm-z80 submodule" ${bundled})
if(Z80LIFT_BUNDLED_LLVM)
  include(BundledLLVM)
  z80lift_configure_llvm()
endif()

find_package(LLVM REQUIRED CONFIG)
message(STATUS "Using LLVM ${LLVM_PACKAGE_VERSION} from ${LLVM_DIR}")
if(Z80LIFT_BUNDLED_LLVM)
  z80lift_add_llvm_target()
endif()

include(Bitcode)

# Build with the same definitions and RTTI setting as LLVM.
separate_arguments(LLVM_DEFINITIONS_LIST NATIVE_COMMAND ${LLVM_DEFINITIONS})
add_definitions(${LLVM_DEFINITIONS_LIST})
if(NOT LLVM_ENABLE_RTTI)
  add_compile_options(-fno-rtti)
endif()
include_directories(SYSTEM ${LLVM_INCLUDE_DIRS})

# z80lift_llvm_libs(<var> <component>...): the libraries for the components,
# or the single LLVM library when LLVM is built as one.
function(z80lift_llvm_libs var)
  if(LLVM_LINK_LLVM_DYLIB)
    set(${var} LLVM PARENT_SCOPE)
  else()
    llvm_map_components_to_libnames(libs ${ARGN})
    set(${var} ${libs} PARENT_SCOPE)
  endif()
endfunction()

add_subdirectory(core)
add_subdirectory(lifter)
add_subdirectory(tester)

if(Z80LIFT_BUNDLED_LLVM)
  z80lift_depend_on_llvm(${PROJECT_SOURCE_DIR})
endif()
