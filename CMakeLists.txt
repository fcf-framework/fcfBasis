cmake_minimum_required(VERSION 3.0...${CMAKE_VERSION})


set(PROJECT_NAME fcfBasisTest)

project(${PROJECT_NAME})

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /bigobj /MP")
  if(CMAKE_BUILD_TYPE STREQUAL "Release")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /O2 /Ob1 /GL /LTCG")
  else()
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ")
  endif()
  message("MSVC")
else()
  if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    # -Og оптимизирует код, сохраняя отладочную информацию, вместо -fno-inline-functions
    #set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -O0 -g -fno-inline -fstandalone-debug -gdwarf-4")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -O0 -g")
    #set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -O0 -g -ftemplate-backtrace-limit=0")
    #set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-sfinae-incomplete -O0 -g")
  else()
    #set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG -march=native")
    set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG -march=native -ftemplate-backtrace-limit=0")
  endif()
  #set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pedantic")
  #set(CMAKE_CXX_FLAGS_RELEASE "-O4")
endif()





include_directories(SYSTEM ${CMAKE_SOURCE_DIR}/test/libraries)

add_subdirectory(./test/tests)
add_subdirectory(./test/empty)
add_subdirectory(./test/shared)
add_subdirectory(./examples/fcf_basis_variant_basic)
add_subdirectory(./examples/fcf_basis_variant_container)
add_subdirectory(./examples/fcf_basis_foreach)
add_subdirectory(./examples/fcf_basis_type)
add_subdirectory(./examples/fcf_basis_static_vector)
add_subdirectory(./examples/fcf_basis_exception)
add_subdirectory(./examples/fcf_basis_convert)
add_subdirectory(./examples/readme_examples/fcf_basic_readme_type)
add_subdirectory(./examples/readme_examples/fcf_basic_readme_variant)
add_subdirectory(./examples/readme_examples/fcf_basic_readme_call)
add_subdirectory(./examples/readme_examples/fcf_basic_readme_specifier)
add_subdirectory(./examples/readme_examples/fcf_basic_readme_foreach)
add_subdirectory(./examples/readme_examples/fcf_basic_readme_static_vector)
add_subdirectory(./examples/readme_examples/fcf_basic_readme_exceptions)

