// expect: rejected cerastes-side_effect_not_evaluated @ L11
// expect: rejected cerastes-unsupported_type @ L11
// twin: tests/scalar/array_bound_sizeof_call.cpp
// Pins: record 0084 C4, re-read B2 (B1): a call in a bound whose return type holds a type of the library (`std::messages_base::catalog` is `int` for libc++, which cerastes reads, and another size for libstdc++: 4 in every binary where 8 was verified). No
// library type can be written without a header of the library, which alone refuses the call (reject_array_bound_call_library_header_wrong.cpp): the two rules refuse here together
#include <cerastes.h>
#include <locale>
struct R { std::messages_base::catalog a; };
R make(int k);

int of_a_library_type_in_a_return() CERASTES_ENSURES(r, r == 8) { [[maybe_unused]] char b[sizeof(make(1))] = {}; return (int)sizeof(b); }  // <- here
