// expect: rejected cerastes-config_macro_read @ L11
// mode: c++20
// twin: tests/annotations/build_check_libstdcxx.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: record 0083 item 6, the exemption from `config_macro_read`: the accepted check does not excuse the name where `##` forms it elsewhere.
#include <cstddef>
#include <cerastes.h>

#define P(a, b) a##b
CERASTES_BUILT_WITH_LIBSTDCXX(16);
int P(CERASTES_BUILT_WITH_, LIBSTDCXX);

int main() { return 0; }
