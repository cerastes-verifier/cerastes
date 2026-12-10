// expect: error postcondition @ L13
// mode: c23, c++20
// twin: tests/annotations/seq_take_drop_cat.c
// Pins: 0074 item 2: the parts in the wrong order (`drop ++ take` is not the sequence)
// Pre-registered from record 0074 (Part A), before any run: postcondition at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool wrong_order(cerastes_seq(int) s, size_t n)
    CERASTES_REQUIRES(n <= cerastes_seq_len(s))
    CERASTES_ENSURES(r, r)
{
  return cerastes_seq_concat(cerastes_seq_drop(s, n), cerastes_seq_take(s, n)) == s;  // <- here
}
