// expect: rejected cerastes-config_macro_read @ L11
// mode: c++20
// twin: tests/annotations/build_check_other_names.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: Pins: record 0083 item 6, the exemption from `config_macro_read`: nor of a `#pragma pop_macro` of one: a pop can leave the name undefined; in a skipped group as well.
#include <cstddef>
#include <cerastes.h>
#if 0
#pragma pop_macro("_GLIBCXX_DEBUG")
#endif
CERASTES_BUILT_WITH_LIBSTDCXX(16);
int main() { return 0; }
