// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 2 (`cerastes_seq_concat(s, t)`): lengths, the neutral element on both sides, an element of the first part
// Pre-registered from record 0074 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool concat_facts(cerastes_seq(int) a, cerastes_seq(int) b)
    CERASTES_ENSURES(r, r)
{
  return cerastes_seq_len(cerastes_seq_concat(a, b)) >= cerastes_seq_len(a) && cerastes_seq_len(cerastes_seq_concat(a, b)) >= cerastes_seq_len(b) && cerastes_seq_concat(a, cerastes_seq_empty(int)) == a && cerastes_seq_concat(cerastes_seq_empty(int), a) == a;
}

CERASTES_PURE bool concat_head(cerastes_seq(int) a, cerastes_seq(int) b)
    CERASTES_REQUIRES(0 < cerastes_seq_len(a))
    CERASTES_ENSURES(r, r)
{
  return cerastes_seq_at(cerastes_seq_concat(a, b), 0) == cerastes_seq_at(a, 0);
}
