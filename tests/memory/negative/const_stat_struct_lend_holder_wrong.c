// expect: error check @ L30
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_lend_holder.c
// Pins: after the lend the holder claims that the callee's result is not the member it read
// Expected from record 0078 item 5 (S15), before any run of the file
#include <cerastes.h>
#include <stddef.h>

struct triple {
  int m0;
  int m1;
  int m2;
};

static const struct triple A = {1, 2, 3};

static int get(const struct triple *p)
    CERASTES_REQUIRES(cerastes_reads(p->m1))
    CERASTES_ENSURES(r, cerastes_reads(p->m1) && r == p->m1)
{
  return A.m0 == 1 ? p->m1 : 0;
}

int holder(const struct triple *p)
    CERASTES_REQUIRES(cerastes_reads(p->m1))
    CERASTES_ENSURES(r, cerastes_reads(p->m1) && r == 1)
{
  int v = A.m0;
  int w = get(p);
  CERASTES_CHECK(w != p->m1);  // <- here
  return w == p->m1 ? v : 0;
}

int main(void)
{
  const struct triple lo = {1, 2, 3};
  int r = holder(&lo);
  CERASTES_CHECK(r == 1);
  return r - 1;
}
