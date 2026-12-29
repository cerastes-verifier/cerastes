// expect: rejected cerastes-side_effect_not_evaluated @ L12
// expect: rejected cerastes-unsupported_type @ L12
// expect: rejected cerastes-side_effect_not_evaluated @ L13
// expect: rejected cerastes-unsupported_type @ L13
// twin: tests/scalar/array_bound_sizeof_call.cpp
// Pins: record 0084 C4, re-read B2 (B1): a call in a bound of a function whose return type is deduced is refused: the type is taken from the body, and a body can be one that compilers read differently (`g("ab")` over `char *` and `bool`). The names say
// what each callee writes; the values are the ones that every compiler gives, so only the refusal fails the test
#include <cerastes.h>
inline auto deduced(int k) { return k; }
inline decltype(auto) deduced_decltype(int k) { return k + 0L; }

unsigned long of_auto() CERASTES_ENSURES(r, r == 4) { [[maybe_unused]] char b[sizeof(deduced(1))] = {}; return sizeof(b); }  // <- 1
unsigned long of_decltype_auto() CERASTES_ENSURES(r, r == 8) { [[maybe_unused]] char b[sizeof(deduced_decltype(1))] = {}; return sizeof(b); }  // <- 2
