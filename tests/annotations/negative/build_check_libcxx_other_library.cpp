// expect: rejected undefined_identifier @ L10
// expect: rejected undefined_identifier @ L10
// mode: c++20
// twin: tests/annotations/build_check_libcxx.cpp
// verify-options: --stdlib=libc++
// Pins: record 0083 item 6, twin: the check of libstdc++ fails under libc++.
#include <cstddef>
#include <cerastes.h>

CERASTES_BUILT_WITH_LIBSTDCXX(16);

int main() { return 0; }
