// expect: error postcondition @ L39
// mode: c23, c++20
// twin: tests/memory/heap_struct_array_member_moved_read.c
// Pins: F18 (i), the way out is not vacuous: where the second structure's element is another value, the read after the loop is not the ensured one
// Pre-registered (M4.8 session 2) from the outcome, c23, of a probe on this session's build, before this file's first run: the one error at the `return`. Corrected from four iterations to three at the session's review (after four, `q` ends at `p`'s block again: the negative one was then a right program), and run again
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
  r->v[0] = 3;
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
