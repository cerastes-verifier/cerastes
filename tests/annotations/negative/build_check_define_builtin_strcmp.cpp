// expect: rejected cerastes-config_macro_read @ L13
// mode: c++20
// twin: tests/annotations/build_check_libstdcxx.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: Pins: record 0083 item 6 (ii), the exemption from `config_macro_read`: nor of a `#define` of `__builtin_strcmp`, which the line compares with, that only the build reads.
#include <cstddef>
#include <cerastes.h>
#include <vector>
#ifndef __CERASTES__
constexpr int always_equal(const char*, const char*) { return 0; }
#define __builtin_strcmp always_equal
#endif
CERASTES_BUILT_WITH_LIBSTDCXX(16);
int main() { return 0; }
