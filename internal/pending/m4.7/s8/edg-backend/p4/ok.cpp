#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int K(int x) CERASTES_ENSURES(r, r >= 0);

struct holder {
  K *cb;
  int k;
};

static int zero(int x) CERASTES_ENSURES(r, r == 0)
{
  (void)x;
  return 0;
}

CERASTES_PREDICATE bool armed(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb != nullptr;
}

CERASTES_PREDICATE bool maybe(struct holder *h)
{
  return h == nullptr || (cerastes_owns_block(h) && h->cb != nullptr);
}

CERASTES_PURE K *get(struct holder *h)
    CERASTES_REQUIRES(armed(h))
    CERASTES_ENSURES(r, r != nullptr)
{
  return cerastes_unfolding(armed(h), h->cb);
}

CERASTES_PURE K *get_maybe(struct holder *h)
    CERASTES_REQUIRES(maybe(h))
{
  return cerastes_unfolding(maybe(h), h == nullptr ? nullptr : h->cb);
}

CERASTES_PURE int is_zero_cb(struct holder *h)
    CERASTES_REQUIRES(armed(h))
{
  return cerastes_unfolding(armed(h), h->cb == zero ? 1 : 0);
}

static struct holder *create(void)
    CERASTES_ENSURES(r, armed(r) && get(r) == zero && get(r) != nullptr && is_zero_cb(r) == 1)
{
  struct holder *h = (struct holder *)malloc(sizeof(struct holder));
  if (h == nullptr) {
    abort();
  }
  h->cb = zero;
  h->k = 0;
  CERASTES_FOLD(armed(h));
  return h;
}

static void same(struct holder *h)
    CERASTES_REQUIRES(armed(h) && get(h) == zero)
    CERASTES_ENSURES(armed(h) && get(h) == cerastes_old_value(get(h)) && get(h) == zero)
{
  CERASTES_UNFOLD(armed(h));
  h->k = 1;
  CERASTES_FOLD(armed(h));
  CERASTES_CHECK(get(h) == zero);
}

static K *take(struct holder *h)
    CERASTES_REQUIRES(armed(h))
    CERASTES_ENSURES(r, armed(h) && r == get(h))
{
  CERASTES_UNFOLD(armed(h));
  K *c = h->cb;
  CERASTES_FOLD(armed(h));
  return c;
}

static void both(struct holder *a, struct holder *b)
    CERASTES_REQUIRES(armed(a) && armed(b) && get(a) == get(b))
    CERASTES_ENSURES(armed(a) && armed(b) && get(a) == get(b))
{
}

static void loop(struct holder *h, int n)
    CERASTES_REQUIRES(armed(h) && get(h) == zero)
    CERASTES_ENSURES(armed(h) && get(h) == zero)
{
  int i = 0;
  CERASTES_INVARIANT(armed(h) && get(h) == zero && 0 <= i && i <= INT_MAX)
  CERASTES_DECREASES(n > i ? n - i : 0)
  while (i < n) {
    i += 1;
  }
}

static void nul(void)
{
  struct holder *none = nullptr;
  CERASTES_FOLD(maybe(none));
  CERASTES_CHECK(get_maybe(none) == nullptr);
  CERASTES_UNFOLD(maybe(none));
}
