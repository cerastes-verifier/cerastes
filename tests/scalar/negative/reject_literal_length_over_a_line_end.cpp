// expect: rejected cerastes-unsupported_expression @ L12
// expect: rejected cerastes-unsupported_expression @ L14
// mode: c++20
// twin: tests/scalar/literal_lengths_raw.cpp
// Pins: record 0084, half B session b2 part 3 (a): refused although right (every binary returns 4 and 5; home M8): a length that a written bound takes from a literal whose own text runs over a line's end, a raw one as a macro's argument, or from a
// literal with a line splice inside a macro
#include <cerastes.h>

#define ID(x) x
#define SPLICED "ab\
cd"
unsigned long of_a_raw_literal_over_two_lines() CERASTES_ENSURES(r, r == 4) { char b[sizeof(ID(R"(a
b)"))]; return sizeof(b); }
unsigned long of_a_spliced_literal() CERASTES_ENSURES(r, r == 5) { char b[sizeof(SPLICED)]; return sizeof(b); }
