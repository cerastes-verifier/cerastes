# EDG's cfe_main (edg_fe) calls back_end() (cerastes_backend), which calls back into EDG.  GNU ld reads each static
# archive once, left to right, so on Linux the two are a group it rescans (decision 0031 item 4); macOS's linker
# resolves the cycle itself.
if(APPLE)
  set(CERASTES_FE_LIBS cerastes_backend edg_fe)
  set(CERASTES_VERIFY_LIBS cerastes_backend cerastes_vir cerastes_viper edg_fe)
else()
  set(CERASTES_FE_LIBS "$<LINK_GROUP:RESCAN,cerastes_backend,edg_fe>")
  set(CERASTES_VERIFY_LIBS "$<LINK_GROUP:RESCAN,cerastes_backend,edg_fe>" cerastes_vir cerastes_viper)
endif()

add_executable(cerastes-fe main.cpp edg_args.cpp)
target_link_libraries(cerastes-fe PRIVATE ${CERASTES_FE_LIBS})
target_compile_features(cerastes-fe PRIVATE cxx_std_20)
target_compile_options(cerastes-fe PRIVATE ${CERASTES_WARNINGS})

# `cerastes verify` (decision 0011).  The tool locations are fixed at configure time (0011 item 3): scripts/bootstrap.sh
# passes them once it has found them (it configures twice: the first time without them, to build cerastes-fe).
set(CERASTES_JAVA "" CACHE FILEPATH "java of JDK 17, for Silicon")
set(CERASTES_SILICON_JAR "" CACHE FILEPATH "silicon.jar")
set(CERASTES_Z3_EXE "" CACHE FILEPATH "the pinned Z3")
set(CERASTES_CLANG_VERSION "" CACHE STRING "the clang version EDG emulates (EDG's --clang_version)")
# The installed C++ libraries (decision 0083 item 1): a list of rows `value|name|major|directories|search list`, the
# default first; the directories and the search list are colon-separated.
set(CERASTES_CXX_LIBRARY_TABLE "" CACHE STRING "the table of the installed C++ libraries, the default first")
set(CERASTES_C_SYS_INCLUDES "" CACHE STRING "colon-separated C system include directories")
set(CERASTES_EDG_BASE "" CACHE PATH "EDG_BASE: the directory with EDG's lib/ data")
if(CERASTES_JAVA AND CERASTES_SILICON_JAR AND CERASTES_Z3_EXE AND CERASTES_CLANG_VERSION
   AND CERASTES_CXX_LIBRARY_TABLE AND CERASTES_C_SYS_INCLUDES AND CERASTES_EDG_BASE)
  set(CERASTES_INCLUDE_DIR "${CMAKE_SOURCE_DIR}/include")
  set(CERASTES_CXX_LIBRARY_ROWS "")
  foreach(row IN LISTS CERASTES_CXX_LIBRARY_TABLE)
    if(NOT row MATCHES "^([^|\"\\]+)\\|([^|\"\\]+)\\|([0-9]+)\\|([^|\"\\]+)\\|([^|\"\\]+)$")
      message(FATAL_ERROR "CERASTES_CXX_LIBRARY_TABLE: malformed row `${row}`")
    endif()
    string(APPEND CERASTES_CXX_LIBRARY_ROWS
           " {\"${CMAKE_MATCH_1}\", \"${CMAKE_MATCH_2}\", ${CMAKE_MATCH_3}, \"${CMAKE_MATCH_4}\", \"${CMAKE_MATCH_5}\"},")
  endforeach()
  # vlibc (decision 0046): its include/ holds the shim directory vlibc/ (which shadows <stdlib.h>) and <vlibc/...>.
  # The fixture directory is the second library directory of the `library_fixture` self-test hook (item 10); it is
  # compiled in as a path and need not exist.
  set(CERASTES_VLIBC_INCLUDE_DIR "${CERASTES_VLIBC_DIR}/include")
  execute_process(COMMAND git -C "${CERASTES_VLIBC_DIR}" rev-parse --short HEAD
                  RESULT_VARIABLE CERASTES_VLIBC_GIT_STATUS OUTPUT_VARIABLE CERASTES_VLIBC_COMMIT
                  OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
  if(NOT CERASTES_VLIBC_GIT_STATUS EQUAL 0 OR NOT CERASTES_VLIBC_COMMIT)
    set(CERASTES_VLIBC_COMMIT "unknown")
  endif()
  set(CERASTES_VLIBC_SOURCE_DIR "${CERASTES_VLIBC_DIR}/src")
  set(CERASTES_VLIBC_SOURCE_FIXTURE_DIR "${CMAKE_SOURCE_DIR}/tests/vlibc/negative")
  set(CERASTES_LIBRARY_FIXTURE_DIR "${CMAKE_SOURCE_DIR}/scripts/testdata/library_fixture/include")
  set(CERASTES_SYSTEM_FIXTURE_DIR "${CMAKE_SOURCE_DIR}/scripts/testdata/system_fixture/include")
  configure_file(tool_paths.h.in "${CMAKE_CURRENT_BINARY_DIR}/tool_paths.h" @ONLY)
  # It splits two preprocessor outputs of megabytes into tokens on every run: optimized in the unoptimized build too.
  set_source_files_properties(two_readings.cpp PROPERTIES COMPILE_OPTIONS "-O2")
  add_executable(cerastes
    verify_main.cpp edg_args.cpp silicon.cpp silicon_output.cpp report.cpp pipeline.cpp selftest.cpp two_readings.cpp
    pragma_gate.cpp cxx_library.cpp compiler_query.cpp)
  target_include_directories(cerastes PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
  target_link_libraries(cerastes PRIVATE ${CERASTES_VERIFY_LIBS})
  target_compile_features(cerastes PRIVATE cxx_std_20)
  target_compile_options(cerastes PRIVATE ${CERASTES_WARNINGS})
else()
  message(STATUS "cerastes verify: tool locations not given (CERASTES_JAVA, CERASTES_SILICON_JAR, "
                 "CERASTES_Z3_EXE, CERASTES_CLANG_VERSION, CERASTES_CXX_LIBRARY_TABLE, CERASTES_C_SYS_INCLUDES, "
                 "CERASTES_EDG_BASE): target `cerastes` not defined")
endif()
