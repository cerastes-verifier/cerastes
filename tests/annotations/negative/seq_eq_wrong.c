// expect: error postcondition @ L12
// mode: c23, c++20
// twin: tests/annotations/seq_equal.c
// Pins: 0074 item 2: `_concat` is not commutative
// Pre-registered from record 0074 (Part A), before any run: postcondition at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool commutes(cerastes_seq(int) a, cerastes_seq(int) b)
    CERASTES_ENSURES(r, r)
{
  return cerastes_seq_concat(a, b) == cerastes_seq_concat(b, a);  // <- here
}
