// expect: rejected cerastes-config_macro_read @ L9
// mode: c++20
// twin: tests/annotations/build_check_libstdcxx.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: record 0083 item 6, the exemption from `config_macro_read`: the name read in a directive is a read.
#include <cstddef>
#include <cerastes.h>

#ifdef CERASTES_BUILT_WITH_LIBSTDCXX
#endif

int main() { return 0; }
