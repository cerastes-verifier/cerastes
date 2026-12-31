// expect: rejected cerastes-config_macro_read @ L11
// mode: c++20
// twin: tests/annotations/build_check_other_condition.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: record 0083 item 6, the exemption from `config_macro_read`: nor in a group inside such a group, whatever the inner condition.
#include <cstddef>
#include <cerastes.h>

#if defined(__CERASTES__)
#ifdef __linux__
CERASTES_BUILT_WITH_LIBSTDCXX(16);
#endif
#endif

int main() { return 0; }
