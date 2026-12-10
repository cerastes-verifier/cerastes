// expect: error postcondition @ L13
// mode: c23, c++20
// twin: tests/annotations/seq_reverse.c
// Pins: 0074 item 7: a reverse that drops the head: the result is one shorter than the argument
// Pre-registered from record 0074 (Part A), before any run: postcondition at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(int) seq_reverse(cerastes_seq(int) s)
    CERASTES_ENSURES(r, cerastes_seq_len(r) == cerastes_seq_len(s))
    CERASTES_DECREASES(cerastes_seq_len(s))
{
  return cerastes_seq_len(s) == 0 ? cerastes_seq_empty(int) : cerastes_seq_concat(seq_reverse(cerastes_seq_drop(s, 1)), cerastes_seq_empty(int));  // <- here
}
