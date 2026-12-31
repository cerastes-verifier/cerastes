// expect: rejected undefined_identifier @ L9
// expect: rejected undefined_identifier @ L9
// mode: c++20
// twin: tests/annotations/build_check_libstdcxx.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: record 0083 item 6, twin: the check stands after the program's includes; before any header of the library it fails.
#include <cerastes.h>

CERASTES_BUILT_WITH_LIBSTDCXX(16);
#include <cstddef>

int main() { return 0; }
