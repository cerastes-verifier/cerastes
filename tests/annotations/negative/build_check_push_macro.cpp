// expect: rejected cerastes-config_macro_read @ L9
// mode: c++20
// twin: tests/annotations/build_check_other_names.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: Pins: record 0083 item 6, the exemption from `config_macro_read`: no line of a program that holds a `#pragma push_macro` of a name that the line tests.
#include <cstddef>
#include <cerastes.h>
#pragma push_macro("_GLIBCXX_DEBUG")
CERASTES_BUILT_WITH_LIBSTDCXX(16);
int main() { return 0; }
