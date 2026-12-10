// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 4: a sequence result carries its element range as an implied `ensures`, proved with the body and used by a caller: `head` below verifies only because `fill`'s result is known to hold `signed char`s (dropping the implied `ensures` or its use makes this test fail)
// Pre-registered from record 0074 (Part A), before any run: verifies in both modes; `fill` is recursive, so its body is not unfolded at the application in `head`: the range comes from the implied `ensures`
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(signed char) fill(size_t n)
    CERASTES_ENSURES(r, cerastes_seq_len(r) == n)
    CERASTES_DECREASES(n)
{
  return n == 0 ? cerastes_seq_empty(signed char) : cerastes_seq_concat(fill(n - 1), cerastes_seq_of(signed char, 1));
}

CERASTES_PURE int head(size_t n)
    CERASTES_REQUIRES(0 < n)
    CERASTES_ENSURES(r, -128 <= r && r <= 127)
{
  return cerastes_seq_at(fill(n), 0);
}
