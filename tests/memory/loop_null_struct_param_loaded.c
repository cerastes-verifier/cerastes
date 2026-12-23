// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 19d (S16): the other root is loaded (`*pp`, which may be null): the place of the pointer local `b` is apart by receiver from the members of `**pp` only where `*pp` is not null
// Pre-registered from record 0065 item 19d and .claude/plans/s16-leak-receiver-lend.md section 3 (lane B), before any run; corrected after the first run on the base: no `ensures` returns `**pp`, which fails without any loop (S16 il-analyst-b, probe l2_loaded_noloop.c)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct pair {
  int a;
  int b;
};

void f(struct pair **pp, int n)
    CERASTES_REQUIRES(0 <= n && n <= 100 && cerastes_owns(*pp) && (*pp == NULL || cerastes_owns(**pp)))
    CERASTES_ENSURES(cerastes_owns(*pp))
{
  int *b = (int *)malloc(sizeof(int));
  if (b == NULL) {
    return;
  }
  *b = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *b = i;
    if (*pp != NULL) {
      (*pp)->b = i;
    }
    i++;
  }
  free(b);
}
