// expect: error check @ L31
// mode: c23, c++20
// twin: tests/memory/loop_null_struct_param_global.c
// Pins: 0065 item 19d (S16): a false check after the loop on a global cell: the loop writes `g`, so it does not keep the value it had before the loop
// Pre-registered from record 0065 item 19d and .claude/plans/s16-leak-receiver-lend.md section 3 (lane B), before any run of this file
#include <cerastes.h>
#include <stddef.h>

struct pair {
  int a;
  int b;
};

int g;

void f(struct pair *o, int n)
    CERASTES_REQUIRES((o == NULL || cerastes_owns(*o)) && cerastes_owns(g) && 1 <= n && n <= 100)
    CERASTES_ENSURES((o == NULL || cerastes_owns(*o)) && cerastes_owns(g))
{
  g = -1;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (o != NULL) {
      o->a = i;
    }
    g = i;
    i++;
  }
  CERASTES_CHECK(g == -1);  // <- here
}
