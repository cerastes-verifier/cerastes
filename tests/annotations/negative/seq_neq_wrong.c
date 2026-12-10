// expect: error postcondition @ L12
// mode: c23, c++20
// twin: tests/annotations/seq_equal.c
// Pins: 0074 item 2: `!=` of a sequence with an equal sequence (here: with itself concatenated with the empty one) is false
// Pre-registered from record 0074 (Part A), before any run: postcondition at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool differs(cerastes_seq(int) a)
    CERASTES_ENSURES(r, r)
{
  return a != cerastes_seq_concat(a, cerastes_seq_empty(int));  // <- here
}
