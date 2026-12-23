// expect: error check @ L35
// mode: c23, c++20
// twin: tests/memory/fnptr_ext_static_cover_fact_leaf.c
// Pins: the fact of `*r` says nothing about the structure's leaf `s.b` where the result is the other function's `static int` (il-analyst's pair h)
// Written by the il-analyst of M4.7 session 5 for the merge of S16's main; verified before the merge
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>
#include <limits.h>

struct two
{
  int a;
  int b;
};

static int *getg(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int g;
  return &g;
}

int *make(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 5);

static int *get(int k)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct two s;
  s.b = 1;
  int *g = getg();
  int *q = make();
  if (q == g) {
    CERASTES_CHECK(s.b == 5);  // <- here
  }
  return k ? &s.a : &s.b;
}

void use(void)
{
  int *p = get(0);
  *p = 2;
}
