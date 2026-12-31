// expect: rejected cerastes-config_macro_read @ L11
// expect: rejected cerastes-config_macro_read @ L12
// mode: c++20
// twin: tests/annotations/build_check_libstdcxx.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: record 0083 item 6, the exemption from `config_macro_read`: no other macro's invocation spans the check: an argument is expanded before it is substituted and has no parent.
#include <cstddef>
#include <cerastes.h>

#define ID(x) x
ID(
CERASTES_BUILT_WITH_LIBSTDCXX(16)
);

int main() { return 0; }
