# CMakeList.txt : CMake project for IBKR_CMAKE_MEAN_REVERSION, include source and define
# project specific logic here.

# Enable Hot Reload for MSVC compilers if supported.
if(MSVC)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>")
endif()

cmake_minimum_required (VERSION 3.25)
project (IBKR_SMA_ALGORITHM LANGUAGES CXX)

# Enforcing modern C++ standard
set (CMAKE_CXX_STANDARD 23)
set (CMAKE_CXX_STANDARD_REQUIRED ON)
set (CMAKE_EXPORT_COMPILE_COMMANDS ON)

include (FetchContent)

#######################################
# Options ((these can be specified in cmake command line or modying CmakePresets.json))
option(BUILD_TWS_API "Build TWS API integration wrapper and generate protobuf sources" OFF)
option(ENABLE_COVERAGE "Instrument the build for gcov/lcov reports" OFF)
option(ENABLE_CLANG_TIDY "Enable clang-tidy static analysis during builds" OFF)

#########################
# Find vcpkg packages
if(BUILD_TWS_API)
	find_package (protobuf CONFIG REQUIRED)
	find_package (unofficial-intelrdfpmathlib CONFIG REQUIRED)
endif()

##############################
if(ENABLE_COVERAGE)
	if(NOT CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
		message(FATAL_ERROR "Code coverage instrumentation is only supported with GCC and Clang.")
	endif()
	message(STATUS "Enabling code coverage instrumentation")
	add_compile_options(--coverage -O0 -g)
	add_link_options(--coverage)
endif()

###############################
if(ENABLE_CLANG_TIDY)
	find_program(CLANG_TIDY_EXE
		NAMES "clang-tidy"
		DOC "Path to clang-tidy executable")
	if(NOT CLANG_TIDY_EXE)
		message(STATUS "ENABLE_CLANG_TIDY is ON, but clang-tidy not found.")
	else()
		message(STATUS "clang-tidy found: ${CLANG_TIDY_EXE}")
		set(CMAKE_CXX_CLANG_TIDY "${CLANG_TIDY_EXE}")
	endif()
endif()


find_package (Threads REQUIRED)
find_package (cpr CONFIG REQUIRED)
find_package (glaze CONFIG REQUIRED)
find_package (magic_enum CONFIG REQUIRED)

enable_testing()

add_subdirectory(src)
add_subdirectory(apps)
add_subdirectory(tests)

# TODO: Add tests and install targets if needed.
