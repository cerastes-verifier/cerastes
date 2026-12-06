// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0069 item 8 (an `E` that reads two members of the unfolded object; two getters over one predicate; the definition check holds: `short` members cannot overflow an `int` sum)
// Pre-registered from record 0069 item 8, before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct pair {
  short a;
  short b;
};

CERASTES_PREDICATE bool pair(struct pair *p)
{
  return cerastes_owns_block(p);
}

CERASTES_PURE int pair_a(struct pair *p)
    CERASTES_REQUIRES(pair(p))
{
  return cerastes_unfolding(pair(p), p->a);
}

CERASTES_PURE int pair_sum(struct pair *p)
    CERASTES_REQUIRES(pair(p))
{
  return cerastes_unfolding(pair(p), p->a + p->b);
}

struct pair *create_pair(short a, short b)
    CERASTES_ENSURES(r, pair(r) && pair_a(r) == a && pair_sum(r) == a + b)
{
  struct pair *p = (struct pair *)malloc(sizeof(struct pair));
  if (p == NULL) {
    abort();
  }
  p->a = a;
  p->b = b;
  CERASTES_FOLD(pair(p));
  return p;
}

int pair_total(struct pair *p)
    CERASTES_REQUIRES(pair(p))
    CERASTES_ENSURES(r, pair(p) && r == cerastes_old_value(pair_sum(p)) && pair_sum(p) == r)
{
  CERASTES_UNFOLD(pair(p));
  int s = p->a + p->b;
  CERASTES_FOLD(pair(p));
  return s;
}

void pair_dispose(struct pair *p)
    CERASTES_REQUIRES(pair(p))
{
  CERASTES_UNFOLD(pair(p));
  free(p);
}

int main(void)
{
  struct pair *p = create_pair(3, 4);
  int s = pair_total(p);
  CERASTES_CHECK(s == 7);
  (void)s;
  pair_dispose(p);
  return 0;
}
