// expect: rejected cerastes-ambiguous_source_text @ none
// mode: c++20
// verify-options: -DBIG=9223372036854775808
// twin: tests/scalar/literal_above_long_max_written_unsigned.c
// Pins: question 2038 (A), a macro defined on the command line: the number is `__int128` for g++. The claim is the front end's own
#include <cerastes.h>

int f() CERASTES_ENSURES(r, r == 1) { return ~BIG > 0 ? 1 : 0; }
