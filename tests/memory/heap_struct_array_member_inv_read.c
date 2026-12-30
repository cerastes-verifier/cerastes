// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: F18 (i-a) (question 2209), the way out of the false alarm negative/heap_struct_array_member_inv_read_false_alarm.c: a loop invariant reads an element of a member array of an allocated structure through a local pointer to the array
// Pre-registered (M4.8 session 2) from the outcome, c23, of a probe of this program without the two lines that use `q` in code (added after the first run, which warned that `q` was unused): verifies
#include <cerastes.h>
#include <stdlib.h>

struct s {
  int v[4];
  int n;
};

int f(void)
    CERASTES_ENSURES(r, r == 0 || r == 1)
{
  struct s *p = (struct s *)malloc(sizeof(struct s));
  if (p == NULL) {
    return 0;
  }
  p->v[0] = 1;
  p->n = 4;
  int *q = p->v;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && q == p->v && q[0] == 1)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    i++;
  }
  CERASTES_CHECK(p->v[0] == 1);
  int first = q[0];
  free(p);
  return first;
}
