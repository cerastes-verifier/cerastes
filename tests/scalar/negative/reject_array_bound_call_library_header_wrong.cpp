// expect: rejected cerastes-side_effect_not_evaluated @ L10
// expect: rejected cerastes-unsupported_type @ L10
// twin: tests/scalar/array_bound_sizeof_call.cpp
// Pins: record 0084 C4, re-read B2 (B1): no call is accepted in a bound of a program that reads a header of the C++ library, even a call of a function that has one declaration here: libstdc++'s <cmath> brings in <stdlib.h>, whose `labs` stands beside the
// program's `char labs(short)` in the g++ build and libc++'s does not, so that `r == 1` was verified and g++ returns 8
#include <cerastes.h>
#include <cmath>
char labs(short c);

int beside_a_library_function() CERASTES_ENSURES(r, r == 1) { [[maybe_unused]] char b[sizeof(labs(1L))] = {}; return (int)sizeof(b); }  // <- here
