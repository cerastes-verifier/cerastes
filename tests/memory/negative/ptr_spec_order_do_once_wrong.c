// expect: error invariant-entry @ L15
// mode: c23, c++20
// twin: tests/memory/ptr_spec_order_do_once.c
// Pins: 0065 item 7 (audit round C-a, finding 5): the twin of ptr_spec_order_do_once.c with the statement false: `p < q` over two arrays does not hold (the statement is "one object and p before q"), so the invariant fails on entry at the invariant clause
// Pre-registered from audit round C-a (finding 5), before any run: invariant-entry at the invariant. UNSURE: on a build that still gives a do-once invariant the code's meaning the first run prints pointer-comparison at the same line instead: that is the same finding 5 (waits on the fix), not a wrong row
#include <cerastes.h>

int once_wrong(void)
{
  int a[2] = {0, 0};
  int b[2] = {0, 0};
  int *p = a;
  int *q = b;
  int y = 0;
  CERASTES_INVARIANT(p < q)  // <- here
  do {
    y += 1;
  } while (0);
  return y + *p + *q;
}
