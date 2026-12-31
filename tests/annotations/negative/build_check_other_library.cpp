// expect: rejected undefined_identifier @ L10
// expect: rejected undefined_identifier @ L10
// mode: c++20
// twin: tests/annotations/build_check_libstdcxx.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: record 0083 item 6, twin: the check of the other library fails; its two names are undeclared.
#include <cstddef>
#include <cerastes.h>

CERASTES_BUILT_WITH_LIBCXX(21);

int main() { return 0; }
