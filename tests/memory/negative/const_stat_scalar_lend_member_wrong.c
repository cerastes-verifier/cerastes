// expect: error check @ L30
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_lend_member.c
// Pins: after the lend the holder claims that the callee's result is not the member it read
// Expected from record 0078 item 5 (S15), before any run of the file
#include <cerastes.h>
#include <stddef.h>

struct pair {
  int k0;
  int k1;
};

static const int KS = 1;

static int get(const struct pair *p)
    CERASTES_REQUIRES(cerastes_reads(p->k1))
    CERASTES_ENSURES(r, cerastes_reads(p->k1) && r == p->k1)
{
  return p->k1;
}

int holder(const struct pair *p)
    CERASTES_REQUIRES(cerastes_reads(p->k1))
    CERASTES_ENSURES(r, cerastes_reads(p->k1) && r == 1)
{
  const int *k = &KS;
  int v = *k;
  int w = get(p);
  CERASTES_CHECK(w != p->k1);  // <- here
  return w == p->k1 ? v : 0;
}

int main(void)
{
  const struct pair lo = {1, 2};
  int r = holder(&lo);
  CERASTES_CHECK(r == 1);
  return r - 1;
}
