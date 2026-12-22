// expect: error null-dereference @ L32
// mode: c23, c++20
// twin: tests/memory/heap_loop_null_root_receiver.c
// Pins: 0065 item 19d (S16): the null test on the other root in the loop's place of `*x` gives no access through the null root: a write of `p->b` without the `p != NULL` test is still reported
// Pre-registered from record 0065 item 19d and .claude/plans/s16-leak-receiver-lend.md section 3 (lane B), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct pair {
  int a;
  int b;
};

void f(int c)
    CERASTES_REQUIRES(0 <= c && c <= 1)
{
  struct pair *p = NULL;
  if (c == 1) {
    p = (struct pair *)calloc(1, sizeof(struct pair));
  }
  int *x = (int *)malloc(sizeof(int));
  if (x == NULL) {
    free(p);
    return;
  }
  *x = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    p->b = i;  // <- here
    *x = i;
    i += 1;
  }
  free(x);
  free(p);
}
