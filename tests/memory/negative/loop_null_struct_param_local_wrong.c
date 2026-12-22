// expect: error check @ L34
// mode: c23, c++20
// twin: tests/memory/loop_null_struct_param_local.c
// Pins: 0065 item 19d (S16): the carried cell of `b = get()` beside a parameter that may be null holds the last value written, `n - 1`: the check that it is `n` is not provable
// Pre-registered from record 0065 item 19d and .claude/plans/s16-leak-receiver-lend.md section 3 (lane B), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct pair {
  int a;
  int b;
};

int *get(void)
    CERASTES_ENSURES(q, q != NULL && cerastes_owns(*q));

void f(struct pair *o, int n)
    CERASTES_REQUIRES(1 <= n && n <= 100 && (o == NULL || cerastes_owns(*o)))
    CERASTES_ENSURES((o == NULL || cerastes_owns(*o)))
{
  int *b = get();
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(i == 0 || *b == i - 1)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *b = i;
    if (o != NULL) {
      o->b = i;
    }
    i++;
  }
  CERASTES_CHECK(*b == n);  // <- here
}

void heap_unit(void)
{
  int *t = (int *)malloc(sizeof(int));
  free(t);
}
