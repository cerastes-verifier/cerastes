// expect: rejected static_assert @ L9
// mode: c++20
// twin: tests/annotations/build_check_libstdcxx15.cpp
// verify-options: --stdlib=libstdc++-15
// Pins: record 0083 item 6, twin: the check of libstdc++ 16 fails under 15.
#include <cstddef>
#include <cerastes.h>

CERASTES_BUILT_WITH_LIBSTDCXX(16);

int main() { return 0; }
