// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 and 0055 item 3: a handed-out `static int` in a function of its own beside a handed-out structure's leaf cover, on a declared-only function with a value fact of `*r` (il-analyst's pair h)
// Written by the il-analyst of M4.7 session 5 for the merge of S16's main; the wrong twin verified before the merge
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
    CERASTES_CHECK(*g == 5);
  }
  return k ? &s.a : &s.b;
}

void use(void)
{
  int *p = get(0);
  *p = 2;
}
