// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 2: a sequence is its first `n` elements followed by the rest, for `n` up to its length
// Pre-registered from record 0074 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool split_joins(cerastes_seq(int) s, size_t n)
    CERASTES_REQUIRES(n <= cerastes_seq_len(s))
    CERASTES_ENSURES(r, r)
{
  return cerastes_seq_concat(cerastes_seq_take(s, n), cerastes_seq_drop(s, n)) == s;
}
