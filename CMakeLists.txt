cmake_minimum_required(VERSION 3.20)
project(StructsAndAlgos LANGUAGES CXX)

# ---- C++ standard ----
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ---- CTest ----
include(CTest)

# =======================================================================================
# Generate the runner script into the build tree (replacement for cmake/run_and_compare.cmake)
# =======================================================================================
set(RUN_AND_COMPARE "${CMAKE_CURRENT_BINARY_DIR}/run_and_compare.cmake")
file(WRITE "${RUN_AND_COMPARE}" [=[
if(NOT DEFINED exe OR NOT DEFINED input OR NOT DEFINED expected OR NOT DEFINED outdir)
  message(FATAL_ERROR "Missing -Dexe= -Dinput= -Dexpected= -Doutdir=")
endif()

file(MAKE_DIRECTORY "${outdir}")

get_filename_component(inbase "${input}" NAME_WE)
string(REGEX REPLACE "^input" "output" outstem "${inbase}")
set(actual "${outdir}/${outstem}.txt")

execute_process(
  COMMAND "${exe}"
  INPUT_FILE "${input}"
  OUTPUT_FILE "${actual}"
  RESULT_VARIABLE run_rv
)
if(NOT run_rv EQUAL 0)
  message(FATAL_ERROR "Program exited with code ${run_rv}")
endif()

file(READ "${actual}"   actual_txt)
file(READ "${expected}" expected_txt)

# Normalize EOLs and trim trailing spaces/tabs per line
string(REPLACE "\r\n" "\n" actual_txt   "${actual_txt}")
string(REPLACE "\r\n" "\n" expected_txt "${expected_txt}")
string(REGEX REPLACE "[ \t]+\n" "\n" actual_txt   "${actual_txt}")
string(REGEX REPLACE "[ \t]+\n" "\n" expected_txt "${expected_txt}")

# Remove a single trailing newline mismatch
if(actual_txt MATCHES ".*\n$" AND NOT expected_txt MATCHES ".*\n$")
  string(REGEX REPLACE "\n$" "" actual_txt "${actual_txt}")
endif()
if(expected_txt MATCHES ".*\n$" AND NOT actual_txt MATCHES ".*\n$")
  string(REGEX REPLACE "\n$" "" expected_txt "${expected_txt}")
endif()

if(NOT actual_txt STREQUAL expected_txt)
  set(norm_actual   "${outdir}/${outstem}.normalized.txt")
  set(norm_expected "${outdir}/${outstem}.expected.normalized.txt")
  file(WRITE "${norm_actual}"   "${actual_txt}")
  file(WRITE "${norm_expected}" "${expected_txt}")
  message(STATUS "Expected: ${expected}")
  message(STATUS "Actual:   ${actual}")
  message(STATUS "Normalized expected: ${norm_expected}")
  message(STATUS "Normalized actual:   ${norm_actual}")
  message(FATAL_ERROR "Output differs (after normalization)")
endif()
]=])

# =======================================================================================
# Helper to add a subproject (expects SUBDIR/main.cpp + input*.txt / output*.txt tests)
# =======================================================================================
function(add_algo_subproject SUBDIR)
  set(SRC "${CMAKE_CURRENT_SOURCE_DIR}/${SUBDIR}/main.cpp")
  if(NOT EXISTS "${SRC}")
    message(STATUS "Skipping ${SUBDIR}: no main.cpp")
    return()
  endif()

  # Target name from subdir, sanitized
  string(REGEX REPLACE "[/\\]" "_" TARGET_NAME "${SUBDIR}")
  add_executable(${TARGET_NAME} "${SRC}")

  # Warnings
  if(MSVC)
    target_compile_options(${TARGET_NAME} PRIVATE /W4 /permissive-)
  else()
    target_compile_options(${TARGET_NAME} PRIVATE -Wall -Wextra -Wpedantic)
  endif()

  # I/O artifacts
  set(OUT_DIR "${CMAKE_CURRENT_BINARY_DIR}/io_tests/${TARGET_NAME}")

  # Base + per-config wrapper directories
  set(CTEST_BASE_DIR "${CMAKE_CURRENT_BINARY_DIR}/ctests")
  file(MAKE_DIRECTORY "${CTEST_BASE_DIR}")
  set(CTEST_CFG_DIR "${CTEST_BASE_DIR}/$<CONFIG>")

  # Find input/output pairs
  file(GLOB INPUTS "${CMAKE_CURRENT_SOURCE_DIR}/${SUBDIR}/input*.txt")
  list(SORT INPUTS)

  foreach(INPUT_FILE IN LISTS INPUTS)
    get_filename_component(IN_BASE "${INPUT_FILE}" NAME)      # inputNN.txt
    string(REPLACE "input" "output" OUT_BASE "${IN_BASE}")    # outputNN.txt
    set(EXPECTED_FILE "${CMAKE_CURRENT_SOURCE_DIR}/${SUBDIR}/${OUT_BASE}")
    if(NOT EXISTS "${EXPECTED_FILE}")
      continue()
    endif()

    set(TEST_NAME "${TARGET_NAME}_${IN_BASE}")

    # 1) Per-config WRAPPER: embeds the resolved exe path
    set(PERCFG_WRAP "${CTEST_CFG_DIR}/${TEST_NAME}.cmake")
    file(GENERATE OUTPUT "${PERCFG_WRAP}" CONTENT
"set(exe \"$<TARGET_FILE:${TARGET_NAME}>\")
set(input \"${INPUT_FILE}\")
set(expected \"${EXPECTED_FILE}\")
set(outdir \"${OUT_DIR}\")
include(\"${RUN_AND_COMPARE}\")
")

    # 2) Stable LAUNCHER: includes the per-config wrapper at test time
    #    Uses CTEST_CONFIGURATION_TYPE when present (ctest -C ...) else falls back.
    set(LAUNCHER "${CTEST_BASE_DIR}/${TEST_NAME}.launch.cmake")
    file(WRITE "${LAUNCHER}" "
if(DEFINED ENV{CTEST_CONFIGURATION_TYPE} AND NOT \"\$ENV{CTEST_CONFIGURATION_TYPE}\" STREQUAL \"\")
  set(_cfg \"\$ENV{CTEST_CONFIGURATION_TYPE}\")
elseif(DEFINED CMAKE_BUILD_TYPE AND NOT \"\${CMAKE_BUILD_TYPE}\" STREQUAL \"\")
  # single-config generators
  set(_cfg \"\${CMAKE_BUILD_TYPE}\")
else()
  # last resort default
  set(_cfg \"Debug\")
endif()
include(\"${CTEST_BASE_DIR}/\${_cfg}/${TEST_NAME}.cmake\")
")

    # 3) Register test: always invoke the stable launcher (no $<CONFIG> here)
    add_test(NAME ${TEST_NAME}
      COMMAND ${CMAKE_COMMAND} -P "${LAUNCHER}"
    )
    set_tests_properties(${TEST_NAME} PROPERTIES LABELS "${TARGET_NAME}")
  endforeach()
endfunction()

# =======================================================================================
# Auto-discover immediate child directories that contain a main.cpp
# =======================================================================================
file(GLOB CHILD_DIRS RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}" "*")
foreach(CH IN LISTS CHILD_DIRS)
  if(IS_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/${CH}")
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${CH}/main.cpp")
      add_algo_subproject("${CH}")
    endif()
  endif()
endforeach()

# =======================================================================================
# Convenience target: build + run tests with the right config
# Usage: cmake --build build --config Debug --target check
# =======================================================================================
add_custom_target(check
  COMMAND "${CMAKE_CTEST_COMMAND}" -C $<IF:$<BOOL:$<CONFIG>>,$<CONFIG>,Debug>
          --output-on-failure
          --test-dir "${CMAKE_BINARY_DIR}"
  USES_TERMINAL
)