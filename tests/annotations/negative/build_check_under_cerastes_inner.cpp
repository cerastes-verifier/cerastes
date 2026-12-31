// expect: rejected cerastes-config_macro_read @ L10
// mode: c++20
// twin: tests/annotations/build_check_other_names.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: Pins: record 0083 item 6, the exemption from `config_macro_read`: nor in a group inside a group on another condition: every group that holds the line is judged.
#include <cstddef>
#include <cerastes.h>
#ifdef __linux__
#ifdef __CERASTES__
CERASTES_BUILT_WITH_LIBSTDCXX(16);
#endif
#endif
int main() { return 0; }
