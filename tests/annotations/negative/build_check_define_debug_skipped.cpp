// expect: rejected cerastes-config_macro_read @ L12
// mode: c++20
// twin: tests/annotations/build_check_libstdcxx.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: Pins: record 0083 item 6 (ii), the exemption from `config_macro_read`: nor where the `#define` stands in a group that cerastes skips and a build with debug mode reads.
#include <cstddef>
#include <cerastes.h>
#include <vector>
#ifdef _GLIBCXX_DEBUG
#define _GLIBCXX_DEBUG _GLIBCXX_DEBUG
#endif
CERASTES_BUILT_WITH_LIBSTDCXX(16);
int main() { return 0; }
