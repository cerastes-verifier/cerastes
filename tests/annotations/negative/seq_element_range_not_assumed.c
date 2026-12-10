// expect: error postcondition @ L13
// mode: c23, c++20
// twin: tests/annotations/seq_element_range_param.c
// Pins: 0074 item 4 ("nothing else is assumed"): an `int` element is in `int`'s range only, not in a smaller one
// Pre-registered from record 0074 (Part A), before any run: postcondition at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int int_range(cerastes_seq(int) s)
    CERASTES_REQUIRES(0 < cerastes_seq_len(s))
    CERASTES_ENSURES(r, r <= 127)
{
  return cerastes_seq_at(s, 0);  // <- here
}
