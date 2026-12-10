// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 6: `cerastes_seq_len(s)` as an operand of a comparison and as a measure is exact: no bound on the length is stated and no `conversion` row fires
// Pre-registered from record 0074 (Part A), before any run: verifies in both modes: the length is compared with constants, with another length and with an unsigned count, and a recursive function descends on it
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int drain(cerastes_seq(int) s)
    CERASTES_DECREASES(cerastes_seq_len(s))
{
  return cerastes_seq_len(s) == 0 ? 0 : drain(cerastes_seq_drop(s, 1));
}

CERASTES_PURE bool length_order(cerastes_seq(int) s, cerastes_seq(int) t, size_t n)
    CERASTES_REQUIRES(n <= cerastes_seq_len(s) && cerastes_seq_len(s) < cerastes_seq_len(t))
    CERASTES_ENSURES(r, r)
{
  return cerastes_seq_len(cerastes_seq_take(s, n)) < cerastes_seq_len(t) && cerastes_seq_len(cerastes_seq_concat(s, t)) >= cerastes_seq_len(t);
}

void use_drain(void)
{
  CERASTES_CHECK(drain(cerastes_seq_empty(int)) == 0);
}
