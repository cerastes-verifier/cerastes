// expect: rejected cerastes-config_macro_read @ L9
// mode: c++20
// twin: tests/annotations/build_check_libstdcxx.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: record 0083 item 6, the exemption from `config_macro_read`: the number is decimal; `020` is 16 and passes the check, and is refused.
#include <cstddef>
#include <cerastes.h>

CERASTES_BUILT_WITH_LIBSTDCXX(020);

int main() { return 0; }
