// expect: rejected cerastes-config_macro_read @ L10
// mode: c++20
// twin: tests/annotations/build_check_libstdcxx.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: record 0083 item 6, the exemption from `config_macro_read`: a check in a skipped group is not an invocation and is refused (a stated limit).
#include <cstddef>
#include <cerastes.h>

#if 0
CERASTES_BUILT_WITH_LIBCXX(21);
#endif

int main() { return 0; }
