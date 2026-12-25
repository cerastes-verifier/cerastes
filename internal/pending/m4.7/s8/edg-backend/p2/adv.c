#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int K(int x) CERASTES_ENSURES(r, r >= 0);

struct holder {
  K *cb;
  int k;
};

static int zero(int x) CERASTES_ENSURES(r, r == 0) { (void)x; return 0; }
static int one(int x) CERASTES_ENSURES(r, r == 1) { (void)x; return 1; }
int decl(int x) CERASTES_ENSURES(r, r >= 0);

/* f's contract applies the predicate that names it */
static int reent(int x) CERASTES_ENSURES(r, r == 3);
CERASTES_PREDICATE bool is_reent(struct holder *h) { return cerastes_owns_block(h) && h->cb == reent; }

/* named only as a nested instance, and first met under a getter's requires */
struct outer { struct holder *next; };
CERASTES_PREDICATE bool is_zero(struct holder *h) { return cerastes_owns_block(h) && h->cb == zero; }
CERASTES_PREDICATE bool is_decl(struct holder *h) { return cerastes_owns_block(h) && h->cb != decl; }
CERASTES_PREDICATE bool wrap(struct outer *o) { return cerastes_owns_block(o) && is_decl(o->next); }

CERASTES_PURE int zero_k(struct holder *h)
    CERASTES_REQUIRES(is_zero(h))
{
  return cerastes_unfolding(is_zero(h), h->k);
}

static int reent(int x)
{
  (void)x;
  return 3;
}

static void use_getter(struct holder *h)
    CERASTES_REQUIRES(is_zero(h) && zero_k(h) == 0)
    CERASTES_ENSURES(is_zero(h))
{
}

static void use_wrap(struct outer *o)
    CERASTES_REQUIRES(wrap(o))
    CERASTES_ENSURES(wrap(o))
{
  CERASTES_UNFOLD(wrap(o));
  CERASTES_FOLD(wrap(o));
}

static void unknown_fold_ne(struct holder *h, K *p)
    CERASTES_REQUIRES(cerastes_owns_block(h) && p != NULL)
{
  h->cb = p;
  CERASTES_FOLD(is_decl(h));
  CERASTES_UNFOLD(is_decl(h));
  free(h);
}

static void unknown_fold_eq(struct holder *h, K *p)
    CERASTES_REQUIRES(cerastes_owns_block(h) && p != NULL)
{
  h->cb = p;
  CERASTES_FOLD(is_zero(h));
  CERASTES_UNFOLD(is_zero(h));
  free(h);
}

static void ne_over_f(struct holder *h)
    CERASTES_REQUIRES(cerastes_owns_block(h))
{
  h->cb = decl;
  CERASTES_FOLD(is_decl(h));
  CERASTES_UNFOLD(is_decl(h));
  free(h);
}

static void eq_over_g(struct holder *h)
    CERASTES_REQUIRES(cerastes_owns_block(h))
{
  h->cb = one;
  CERASTES_FOLD(is_zero(h));
  CERASTES_UNFOLD(is_zero(h));
  free(h);
}

static void eq_call(struct holder *h)
    CERASTES_REQUIRES(is_zero(h))
    CERASTES_ENSURES(is_zero(h))
{
  CERASTES_UNFOLD(is_zero(h));
  int r = h->cb(2);
  CERASTES_CHECK(r >= 0);
  CERASTES_CHECK(r == 0);
  CERASTES_FOLD(is_zero(h));
}

static void reent_ok(struct holder *h)
    CERASTES_REQUIRES(cerastes_owns_block(h))
{
  h->cb = reent;
  CERASTES_FOLD(is_reent(h));
  CERASTES_UNFOLD(is_reent(h));
  free(h);
}
