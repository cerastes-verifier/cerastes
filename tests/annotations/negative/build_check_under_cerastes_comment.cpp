// expect: rejected cerastes-config_macro_read @ L10
// mode: c++20
// twin: tests/annotations/build_check_other_condition.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: Pins: record 0083 item 6, the exemption from `config_macro_read`: a condition that a comment over two lines splits names `__CERASTES__` all the same.
#include <cstddef>
#include <cerastes.h>
#ifdef /*
*/ __CERASTES__
CERASTES_BUILT_WITH_LIBSTDCXX(16);
#endif
int main() { return 0; }
