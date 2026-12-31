// expect: rejected cerastes-config_macro_read @ L10
// expect: rejected cerastes-config_macro_read @ L11
// mode: c++20
// twin: tests/annotations/build_check_libstdcxx.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: record 0083 item 6, the exemption from `config_macro_read`: the check stands in the program's text itself; in a macro of the program its name is read where the macro is defined.
#include <cstddef>
#include <cerastes.h>

#define CHECK CERASTES_BUILT_WITH_LIBSTDCXX(16)
CHECK;

int main() { return 0; }
