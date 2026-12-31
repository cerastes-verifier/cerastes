// expect: rejected cerastes-config_macro_read @ L13
// mode: c++20
// twin: tests/annotations/build_check_libstdcxx.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: record 0083 item 6, the exemption from `config_macro_read`: it is that of an invocation, not of a place: one text of a header read twice, the second time in a macro's argument, is refused there.
#include <cstddef>
#include <cerastes.h>

#define STRING_(...) #__VA_ARGS__
#define STRING(...) STRING_(__VA_ARGS__)
#include "../headers/build_check_twice.h"
;
static_assert(true, STRING(
#include "../headers/build_check_twice.h"
));

int main() { return 0; }
