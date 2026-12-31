// expect: rejected cerastes-config_macro_read @ L11
// mode: c++20
// twin: tests/annotations/build_check_libstdcxx.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: record 0083 item 6, the exemption from `config_macro_read`: no line of a program that holds an `#undef` of a name that the line tests: a build with debug mode would pass it.
#include <cstddef>
#include <cerastes.h>

#include <vector>
#undef _GLIBCXX_DEBUG
CERASTES_BUILT_WITH_LIBSTDCXX(16);

int main() { return 0; }
