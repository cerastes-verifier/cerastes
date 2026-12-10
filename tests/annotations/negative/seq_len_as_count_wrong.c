// expect: error postcondition @ L12
// mode: c23, c++20
// twin: tests/annotations/seq_len_as_count.c
// Pins: 0074 item 5: `take(a, len(a))` is `a`, not the empty sequence
// Pre-registered from record 0074 (Part A), before any run: postcondition at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool whole_is_empty(cerastes_seq(int) a)
    CERASTES_ENSURES(r, r)
{
  return cerastes_seq_take(a, cerastes_seq_len(a)) == cerastes_seq_empty(int);  // <- here
}
