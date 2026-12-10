// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 7: a recursive sequence-valued `pure` function, `seq_reverse`, measure `cerastes_seq_len(s)`, with the implied element-range `ensures` proved with the body and `len(r) == len(s)`
// Pre-registered from record 0074 (Part A), before any run: verifies in both modes (twin: negative/seq_reverse_wrong.c)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(int) seq_reverse(cerastes_seq(int) s)
    CERASTES_ENSURES(r, cerastes_seq_len(r) == cerastes_seq_len(s))
    CERASTES_DECREASES(cerastes_seq_len(s))
{
  return cerastes_seq_len(s) == 0 ? cerastes_seq_empty(int) : cerastes_seq_concat(seq_reverse(cerastes_seq_drop(s, 1)), cerastes_seq_of(int, cerastes_seq_at(s, 0)));
}

CERASTES_PURE bool reverse_of_empty(cerastes_seq(int) s)
    CERASTES_REQUIRES(cerastes_seq_len(s) == 0)
    CERASTES_ENSURES(r, r)
{
  return seq_reverse(s) == cerastes_seq_empty(int);
}
