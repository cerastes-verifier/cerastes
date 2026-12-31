// expect: rejected static_assert @ L9
// mode: c++20; platform: linux
// twin: tests/annotations/build_check_libcxx.cpp
// verify-options: --stdlib=libc++
// Pins: record 0083 item 6, twin: the check of another version of libc++ fails.
#include <cstddef>
#include <cerastes.h>

CERASTES_BUILT_WITH_LIBCXX(20);

int main() { return 0; }
