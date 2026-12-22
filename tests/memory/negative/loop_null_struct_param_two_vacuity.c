// expect: error check @ L32
// mode: c23, c++20
// twin: tests/memory/loop_null_struct_param_two.c
// Pins: 0065 item 19d (S16), the vacuity twin with two roots: on the path where both are null the loop body is reachable and holds `*x`, so a false check there is reported
// Pre-registered from record 0065 item 19d and .claude/plans/s16-leak-receiver-lend.md section 3 (lane B), before any run
#include <cerastes.h>
#include <stddef.h>

struct pair {
  int a;
  int b;
};

void f(struct pair *o, struct pair *r, int *x, int n)
    CERASTES_REQUIRES((o == NULL || cerastes_owns(*o)) && (r == NULL || cerastes_owns(*r)))
    CERASTES_REQUIRES(cerastes_owns(*x) && 0 <= n && n <= 100)
    CERASTES_ENSURES((o == NULL || cerastes_owns(*o)) && (r == NULL || cerastes_owns(*r)))
    CERASTES_ENSURES(cerastes_owns(*x))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *x = i;
    if (o != NULL) {
      o->a = i;
    }
    if (r != NULL) {
      r->b = i;
    }
    if (o == NULL && r == NULL) {
      CERASTES_CHECK(*x == i + 1);  // <- here
    }
    i++;
  }
}
