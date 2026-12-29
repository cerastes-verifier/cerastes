#include "k.h"
struct S { int a; int b; };
static const struct S cs = {1, 2};
static const struct S ca[2] = {{1, 2}, {3, 4}};
int main(void)
{
  keep_slot(&cs.a);
  keep_slot(&cs.a);
  keep_slot(&ca[1].a);
  keep_slot(&ca[1].a);
  struct S v = cs;
  struct S w = ca[1];
  CERASTES_CHECK(v.b == 2 && w.a == 3);
  return 0;
}
