// expect: error check @ L37
// mode: c23, c++20
// twin: tests/memory/heap_loop_null_root_receiver_declared_after.c
// Pins: 0065 item 19b, the twin of the receiver false alarm's workaround: the loop writes `*x` (it ends at 2): the check that it still holds the value from before the loop is not provable
// Pre-registered from S11 session 1's orchestrator message after Audit B, before any run of this file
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
  int *x = (int *)malloc(sizeof(int));
  if (x == NULL) {
    return;
  }
  *x = 0;
  struct pair *p = NULL;
  if (c == 1) {
    p = (struct pair *)calloc(1, sizeof(struct pair));
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (p != NULL) {
      p->a = i;
    }
    *x = i;
    i += 1;
  }
  CERASTES_CHECK(*x == 0);  // <- here
  free(x);
  free(p);
}
