// expect: error check @ L38
// mode: c23, c++20
// twin: tests/memory/heap_loop_null_root_receiver_cell_place.c
// Pins: 0065 item 19d (S16) with 19a's cell place as the asking place: a false check after the loop: the loop writes `*r` through the cell place and keeps `*r == i - 1`, so `*r` is `n - 1`, at least 1, after it
// Pre-registered from record 0065 items 19a and 19d (S16 session 1, after Commit 2; the check of the auditor's probe p13r), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct pair {
  int a;
  int b;
};

int *get(void)
    CERASTES_ENSURES(q, q != NULL && cerastes_owns(*q));

int f(int c, int n)
    CERASTES_REQUIRES(0 <= c && c <= 1 && 2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  struct pair *o = NULL;
  if (c == 1) {
    o = (struct pair *)calloc(1, sizeof(struct pair));
  }
  int *r = get();
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(i == 0 || *r == i - 1)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = i;
    if (o != NULL) {
      o->a = i;
    }
    i++;
  }
  CERASTES_CHECK(*r == 0);  // <- here
  free(o);
  return 0;
}

// the unit has a counted int allocation that `f` does not use
void unrelated(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  int *q = (int *)malloc(n * sizeof(int));
  free(q);
}
