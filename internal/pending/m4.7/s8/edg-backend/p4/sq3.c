#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int K(int x);
struct holder { K *cb; int k; };
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }

CERASTES_PREDICATE bool armed(struct holder *h) { return cerastes_owns_block(h) && h->cb != NULL; }

CERASTES_PURE cerastes_seq(int) vals(struct holder *h)
    CERASTES_REQUIRES(armed(h))
{
  return cerastes_unfolding(armed(h), cerastes_seq_concat(cerastes_seq_of(int, h->cb == inc ? 1 : 0), cerastes_seq_of(int, h->k)));
}

static void u(struct holder *h)
    CERASTES_REQUIRES(armed(h) && vals(h) == cerastes_seq_of(int, 1, 7))
    CERASTES_ENSURES(armed(h) && vals(h) == cerastes_old_value(vals(h)) && cerastes_seq_len(vals(h)) == 2 && cerastes_seq_at(vals(h), 0) == 1)
{
}
static void wrong(struct holder *h)
    CERASTES_REQUIRES(armed(h))
    CERASTES_ENSURES(armed(h) && cerastes_seq_at(vals(h), 0) == 1)
{
}
CERASTES_PURE cerastes_seq(int) bad(struct holder *h)
    CERASTES_REQUIRES(armed(h))
{
  return cerastes_unfolding(armed(h), cerastes_seq_of(int, (cerastes_seq_any_)h->cb == 0));
}
CERASTES_PURE int bad2(struct holder *h)
    CERASTES_REQUIRES(armed(h))
{
  return cerastes_unfolding(armed(h), cerastes_seq_len(cerastes_seq_of(int, 1)) + (h->cb != 0) + ((cerastes_seq_any_)h->cb != 0));
}
static void v(struct holder *h) CERASTES_REQUIRES(armed(h) && cerastes_seq_len(bad(h)) == 1 && bad2(h) == 1) CERASTES_ENSURES(armed(h)) {}
