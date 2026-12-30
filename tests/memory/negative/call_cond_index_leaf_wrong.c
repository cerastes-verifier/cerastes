// expect: error check @ L39
// mode: c23
// c-only: a compound literal is not C++
// twin: tests/memory/call_cond_index_leaf.c
// Pins: record 0086 item 10 (b): element 0 is written only where c is 0
// From record 0086 item 10 (S19 Part C), written after its code
#include <cerastes.h>
#include <stddef.h>

struct S
{
  int n;
  int m[2];
};

struct P
{
  struct S *p;
};

static int one(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

static int gp(struct P s)
    CERASTES_REQUIRES(cerastes_owns(*s.p))
    CERASTES_ENSURES(r, cerastes_owns(*s.p) && s.p->n == 1 && r == 1)
{
  s.p->n = 1;
  return 1;
}

int pass(int c)
{
  struct S v[2] = {};
  int r = one() + gp((struct P){&v[c ? 1 : 0]});
  CERASTES_CHECK(v[0].n == 1);
  return r;
}
