// expect: error permission @ L27
// mode: c23, c++20
// twin: tests/memory/forall_member_code.c
// Pins: 0082 item 6 (F2): an array member of a heap structure is not framed in a loop invariant (T-A): the framing row of the quantified read refuses it (permission); a false alarm that stays (M8)
// Pre-registered from record 0082 item 6 (F2), before the code
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct table {
  int len;
  int val[4];
};

CERASTES_PURE bool zero_at(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] == 0;
}

int on_heap(void)
{
  struct table *t = (struct table *)calloc(1, sizeof(struct table));
  if (t == NULL) {
    abort();
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && cerastes_forall(zero_at, t->val, i)) // <- heap
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    t->val[i] = 0;
    i = i + 1;
  }
  free(t);
  return 0;
}
