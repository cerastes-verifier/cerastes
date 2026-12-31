// expect: rejected cerastes-config_macro_read @ L12
// mode: c++20; platform: linux
// twin: tests/annotations/build_check_other_condition.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: record 0083 item 6, twin: the other library's line in the other branch of the file itself is in a skipped group, and is refused.
#include <cstddef>
#include <cerastes.h>

#ifdef __linux__
CERASTES_BUILT_WITH_LIBSTDCXX(16);
#else
CERASTES_BUILT_WITH_LIBCXX(21);
#endif

int main() { return 0; }
