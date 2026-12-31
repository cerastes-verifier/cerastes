// expect: rejected cerastes-config_macro_read @ L13
// expect: rejected cerastes-config_macro_read @ L14
// mode: c++20
// twin: tests/annotations/build_check_libstdcxx.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: record 0083 item 6, the exemption from `config_macro_read`: no other macro's invocation spans the check: here its expansion would become a string that the program reads, and nothing would be checked.
#include <cstddef>
#include <cerastes.h>

#define STRING_(x) #x
#define STRING(x) STRING_(x)
#define OPEN STRING(
static_assert(true, OPEN
CERASTES_BUILT_WITH_LIBSTDCXX(16)));

int main() { return 0; }
