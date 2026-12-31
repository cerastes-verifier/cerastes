// expect: rejected cerastes-config_macro_read @ L11
// mode: c++20
// twin: tests/annotations/build_check_other_condition.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: Pins: record 0083 item 6, the exemption from `config_macro_read`: nor in a branch of a group of which an `#elif` names `__CERASTES__`.
#include <cstddef>
#include <cerastes.h>
#if 0
int skipped;
#elif defined(__CERASTES__)
CERASTES_BUILT_WITH_LIBSTDCXX(16);
#endif
int main() { return 0; }
