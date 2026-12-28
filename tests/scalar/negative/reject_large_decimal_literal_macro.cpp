// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c++20
// twin: tests/scalar/literal_above_long_max_written_unsigned.c
// Pins: question 2038 (A), behind macro expansion: a macro of the program that expands to a bare decimal number above 9223372036854775807 is refused at the use, also where no replacement list holds the number (here two halves are pasted). The claim is the
// front end's own (g++ 16 returns 0)
#include <cerastes.h>

#define JOIN(a, b) a##b
int of_a_pasted_number() CERASTES_ENSURES(r, r == 1) { return ~JOIN(922337203685, 4775808) > 0 ? 1 : 0; }  // <- here
