// expect: rejected cerastes-config_macro_read @ L12
// mode: c++20
// twin: tests/annotations/build_check_other_condition.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: record 0083 item 6, the exemption from `config_macro_read`: nor in the `#else` of such a group.
#include <cstddef>
#include <cerastes.h>

#ifndef __CERASTES__
int built;
#else
CERASTES_BUILT_WITH_LIBSTDCXX(16);
#endif

int main() { return 0; }
