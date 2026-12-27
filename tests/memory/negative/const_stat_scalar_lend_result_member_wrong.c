// expect: error check @ L45
// twin: tests/memory/const_stat_scalar_lend_result_member.c
// mode: c23, c++20
// Pins: a holder of a `const` scalar lends a member through the pointer a call returned: the split against the held cell
#include <cerastes.h>
#include <stddef.h>

struct pair {
  int k0;
  int k1;
};

static const int KS = 1;

static struct pair *same(struct pair *p)
    CERASTES_REQUIRES(cerastes_reads(p->k1))
    CERASTES_ENSURES(r, cerastes_reads(p->k1) && r == p)
{
  return p;
}

static int get(const struct pair *p)
    CERASTES_REQUIRES(cerastes_reads(p->k1))
    CERASTES_ENSURES(r, cerastes_reads(p->k1) && r == p->k1)
{
  return p->k1;
}

int holder(struct pair *p)
    CERASTES_REQUIRES(cerastes_reads(p->k1))
    CERASTES_ENSURES(r, cerastes_reads(p->k1) && r == 1)
{
  const int *k = &KS;
  int v = *k;
  struct pair *q = same(p);
  int w = get(q);
  CERASTES_CHECK(w == q->k1);
  return w == q->k1 ? v : 0;
}

int main(void)
{
  struct pair lo = {1, 2};
  int r = holder(&lo);
  CERASTES_CHECK(r == 2);  // <- here
  return r - 1;
}
