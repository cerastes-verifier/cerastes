// expect: error permission @ L39
// expect: error permission @ L39
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_lend_result.c
// Pins: the callee given the returned pointer keeps the member: the holder cannot give it back at its closing brace
// Two rows, measured: the block's share is not given back either, since the kept member may be the block's
#include <cerastes.h>
#include <stddef.h>

struct triple {
  int m0;
  int m1;
  int m2;
};

static const struct triple A = {1, 2, 3};

static struct triple *same(struct triple *p)
    CERASTES_REQUIRES(cerastes_owns(p->m1))
    CERASTES_ENSURES(r, cerastes_owns(p->m1) && r == p)
{
  return p;
}

// Another unit defines it: it keeps the member it is given.
void keep(struct triple *p)
    CERASTES_REQUIRES(cerastes_owns(p->m1));

void holder(struct triple *p)
    CERASTES_REQUIRES(cerastes_owns(p->m1))
    CERASTES_ENSURES(cerastes_owns(p->m1))
{
  int v = A.m0;
  if (v != 1) {
    return;
  }
  struct triple *r = same(p);
  keep(r);
}  // <- here

int main(void)
{
  return 0;
}
