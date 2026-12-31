// expect: rejected static_assert @ L10
// mode: c++20
// twin: tests/annotations/build_check_libstdcxx.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: record 0083 item 6, twin: debug mode is one of the switches of the closed list; a build with it is refused.
#define _GLIBCXX_DEBUG
#include <cstddef>
#include <cerastes.h>

CERASTES_BUILT_WITH_LIBSTDCXX(16);

int main() { return 0; }
