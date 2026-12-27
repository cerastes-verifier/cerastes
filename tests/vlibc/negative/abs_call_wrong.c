// expect: error postcondition @ L12
// mode: c23, c++20
// twin: tests/vlibc/abs_call.c
// Pins: the `ensures` of `labs` claims no more than C23 does: the result may be zero
// Pre-registered before any run of this file: postcondition at the closing brace. Corrected after the first run, with the owner's word (2026-12-23): the category was as expected, the line is the `return`'s and not the closing brace's
#include <vlibc/stdlib.h>
#include <cerastes.h>
long magnitude_long(long v)
    CERASTES_REQUIRES(-9223372036854775807L <= v)
    CERASTES_ENSURES(r, 0 < r)
{
  return labs(v);
}
