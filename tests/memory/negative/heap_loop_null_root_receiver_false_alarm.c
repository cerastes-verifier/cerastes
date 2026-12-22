// expect: error permission @ L35
// mode: c23, c++20
// twin: tests/memory/heap_loop_null_root_receiver_nonnull.c
// Pins: FALSE ALARM on a correct program: the loop's place of `*x` is apart by receiver from the member of a structure whose pointer is null (`x != loc(member(p, k), 0)`, not provable for a null `p`); fail closed; record 0065 item 19b names it; home M8; the session that fixes it re-expects this test
// Pre-registered from S11 session 1's il-analyst-b-report-1.md (the probe e_recv_two_locals.c) and record 0065 item 19b, before any run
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
    *x = i;  // <- here
    i += 1;
  }
  free(x);
  free(p);
}
