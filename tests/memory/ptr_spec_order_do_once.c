// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 7 (audit round C-a, finding 5): the invariant of a `do { } while (0)` loop is an annotation like any other, so an ordering in it is a statement and draws no one-object row: `!(p < q)` over two arrays is true and verifies. (do_once lowered the invariant with the code's meaning and printed a pointer-comparison at the invariant line: fail closed; this file waits on that fix)
// Pre-registered from audit round C-a (finding 5), before any run: verifies on a build that lowers a do-once invariant as an annotation. UNSURE: whether the orchestrator builds finding 5's fix this session; until then the first run prints pointer-comparison at the invariant line (the audit's `d01_once_inv.c`)
#include <cerastes.h>

int once_unordered(void)
{
  int a[2] = {0, 0};
  int b[2] = {0, 0};
  int *p = a;
  int *q = b;
  int y = 0;
  CERASTES_INVARIANT(!(p < q))
  do {
    y += 1;
  } while (0);
  *p = 1;
  *q = 2;
  return y + a[0] + b[0];
}
