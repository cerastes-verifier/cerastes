#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

// the call stands in the argument of the call
CERASTES_PURE int inner_bad(int n)
    CERASTES_REQUIRES(0 <= n)
    CERASTES_ENSURES(r, r == 0 && 0 <= r)
    CERASTES_DECREASES(n)
{
  return n == 0 ? 0 : inner_bad(inner_bad(n));
}
// the measure rises
CERASTES_PURE int up_bad(int n)
    CERASTES_REQUIRES(0 <= n && n < 1000)
    CERASTES_ENSURES(r, r == 7)
    CERASTES_DECREASES(n)
{
  return n >= 999 ? 7 : up_bad(n + 1);
}
CERASTES_PURE int up_ok(int n)
    CERASTES_REQUIRES(0 <= n && n < 1000)
    CERASTES_ENSURES(r, r == 7)
    CERASTES_DECREASES(1000 - n)
{
  return n >= 999 ? 7 : up_ok(n + 1);
}
// the measure falls for ever
CERASTES_PURE int below_bad(long long n)
    CERASTES_REQUIRES(n > -1000000)
    CERASTES_ENSURES(r, r == 7)
    CERASTES_DECREASES(n)
{
  return n < -999990 ? 7 : below_bad(n - 1);
}
// the sequence does not get shorter
CERASTES_PURE int seq_bad(cerastes_seq(int) s)
    CERASTES_ENSURES(r, r == 7)
    CERASTES_DECREASES(cerastes_seq_len(s))
{
  return cerastes_seq_len(s) == 0 ? 7 : seq_bad(cerastes_seq_drop(s, 0));
}
// the recursive call stands on the unreachable side only for a part of the values
CERASTES_PURE bool lazy_bad(int n)
    CERASTES_ENSURES(r, !r)
    CERASTES_DECREASES(n > 0 ? n : 0)
{
  return n > 5 && lazy_bad(n);
}
// two components: the second falls while the first rises
CERASTES_PURE int pair_bad(int a, int b)
    CERASTES_REQUIRES(0 <= a && a < 1000 && 0 <= b)
    CERASTES_ENSURES(r, r == 7)
    CERASTES_DECREASES(a, b)
{
  return b == 0 || a == 999 ? 7 : pair_bad(a + 1, b - 1);
}
int main(void)
{
  return 0;
}

struct s10cell {
  int x;
};

CERASTES_PREDICATE bool s10cell(struct s10cell *c)
{
  return cerastes_owns_block(c);
}

void s10cell_touch(struct s10cell *c)
    CERASTES_REQUIRES(s10cell(c))
    CERASTES_ENSURES(s10cell(c))
{
  CERASTES_UNFOLD(s10cell(c));
  c->x = 1;
  CERASTES_FOLD(s10cell(c));
}
