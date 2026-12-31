// expect: rejected cerastes-config_macro_read @ L10
// mode: c++20
// twin: tests/annotations/build_check_libstdcxx.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: record 0083 item 6, the exemption from `config_macro_read`: it is that of one place: of two checks on a line, one in a macro's argument, that one is refused.
#include <cstddef>
#include <cerastes.h>

#define ID(x) x
/* é */ ID(CERASTES_BUILT_WITH_LIBSTDCXX(16)); CERASTES_BUILT_WITH_LIBSTDCXX(16);

int main() { return 0; }
