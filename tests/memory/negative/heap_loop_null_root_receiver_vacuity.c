// expect: error check @ L37
// mode: c23, c++20
// twin: tests/memory/heap_loop_null_root_receiver.c
// Pins: 0065 item 19d (S16): the vacuity twin that S11's hand edit did not run: on the path where `p` is null (where the receiver conjunct of 19d is vacuous) the loop body is reachable and holds `*x`, so a false check there is reported (a body whose two places held one cell would be contradictory and prove it)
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
    if (p != NULL) {
      p->a = i;
    }
    *x = i;
    if (p == NULL) {
      CERASTES_CHECK(*x == i + 1);  // <- here
    }
    i += 1;
  }
  free(x);
  free(p);
}
