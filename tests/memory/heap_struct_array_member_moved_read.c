// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: F18 (i) (question 2209), the way out of the false alarm negative/heap_struct_array_member_moved_read_false_alarm.c: a pointer that the loop moves between two allocated structures, whose element is read after the loop, not in the invariant
// Pre-registered (M4.8 session 2) from the outcome, c23, of a probe of this program on this session's build, before this file's first run: verifies. Corrected from four iterations to three at the session's review (after four, `q` ends at `p`'s block again: the negative one was then a right program), and run again
#include <cerastes.h>
#include <stdlib.h>

struct s {
  int a;
  int v[2];
};

int walk(void)
    CERASTES_ENSURES(res, res == 0 || res == 2)
{
  struct s *p = (struct s *)malloc(sizeof(struct s));
  if (p == NULL) {
    return 0;
  }
  struct s *r = (struct s *)malloc(sizeof(struct s));
  if (r == NULL) {
    free(p);
    return 0;
  }
  p->v[0] = 2;
  r->v[0] = 2;
  struct s *q = p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && (q == p || q == r))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    q = (q == p) ? r : p;
    i += 1;
  }
  int x = q->v[0];
  free(p);
  free(r);
  return x;
}
