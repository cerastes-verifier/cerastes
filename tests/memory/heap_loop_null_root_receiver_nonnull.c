// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 19b (S11 Part B), the control of the receiver false alarm: the same loop (`p->a` under `p != NULL`, then `*x`) where the structure pointer is not null at the loop's entry
// Pre-registered from S11 session 1's il-analyst-b-report-1.md (the probe e_control.c) and record 0065 item 19b, before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct pair {
  int a;
  int b;
};

void f(void)
{
  struct pair *p = (struct pair *)calloc(1, sizeof(struct pair));
  if (p == NULL) {
    return;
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
    i += 1;
  }
  free(x);
  free(p);
}
