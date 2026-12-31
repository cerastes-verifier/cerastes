// expect: rejected cerastes-config_macro_read @ L10
// expect: rejected cerastes-config_macro_read @ L11
// mode: c++20
// twin: tests/annotations/build_check_libstdcxx.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: record 0083 item 6, the exemption from `config_macro_read`: the text at the place of the invocation is the check's own name, not a macro that forms it.
#include <cstddef>
#include <cerastes.h>

#define FORM(n) CERASTES_BUILT_WITH_##LIBSTDCXX
FORM(9)(16);

int main() { return 0; }
