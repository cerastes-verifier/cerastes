// expect: rejected cerastes-config_macro_read @ L9
// mode: c++20
// twin: tests/annotations/build_check_libstdcxx.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: record 0083 item 6, the exemption from `config_macro_read`: it covers the check alone: the name written again on its line without a number is a read.
#include <cstddef>
#include <cerastes.h>

CERASTES_BUILT_WITH_LIBSTDCXX(16); int CERASTES_BUILT_WITH_LIBSTDCXX;

int main() { return 0; }
