// expect: rejected cerastes-program_macro_in_system_file @ L9
// mode: c++20
// twin: tests/annotations/build_check_libstdcxx.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: record 0083 item 6, twin: a switch that the program defines as itself after the includes would pass the check's spelling; another rule refuses it.
#include <cstddef>
#include <cerastes.h>

#define _GLIBCXX_PARALLEL _GLIBCXX_PARALLEL
CERASTES_BUILT_WITH_LIBSTDCXX(16);

int main() { return 0; }
