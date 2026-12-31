// expect: rejected cerastes-config_macro_read @ L12
// mode: c++20
// twin: tests/annotations/build_check_libstdcxx.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: record 0083 item 6, the exemption from `config_macro_read`: nor of a switch that is tested by its value: a build with the old ABI would pass it.
#include <cstddef>
#include <cerastes.h>

#include <string>
#undef _GLIBCXX_USE_CXX11_ABI
enum { _GLIBCXX_USE_CXX11_ABI = 1 };
CERASTES_BUILT_WITH_LIBSTDCXX(16);

int main() { return 0; }
