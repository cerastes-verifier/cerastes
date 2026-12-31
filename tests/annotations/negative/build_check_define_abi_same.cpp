// expect: rejected cerastes-config_macro_read @ L10
// mode: c++20
// twin: tests/annotations/build_check_other_names.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: Pins: record 0083 item 6 (ii), the exemption from `config_macro_read`: no line of a program that holds a `#define` of a name that the line tests, also with the value that the name has: a build with the old ABI would pass it.
#include <cstddef>
#include <cerastes.h>
#include <string>
#define _GLIBCXX_USE_CXX11_ABI 1
CERASTES_BUILT_WITH_LIBSTDCXX(16);
int main() { return 0; }
