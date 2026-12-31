// expect: rejected cerastes-config_macro_read @ L9
// mode: c++20
// twin: tests/annotations/build_check_other_names.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: Pins: record 0083 item 6, the exemption from `config_macro_read`: nor where the `#undef` stands in a header of the program.
#include <cstddef>
#include <cerastes.h>
#include "../headers/build_check_undef.h"
CERASTES_BUILT_WITH_LIBSTDCXX(16);
int main() { return 0; }
