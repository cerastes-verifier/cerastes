// expect: error check @ L36
// mode: c23, c++20
// twin: tests/memory/heap_array_loop_struct_member_ptr.c
// Pins: 0065 items 16, 17 and 19 (H1 audit issue 2): the twin of heap_array_loop_struct_member_ptr.c with one added line at the end of the loop body, `CERASTES_CHECK(i < 0)`, which is false (`i` was just incremented to at least 1): `check` at that line, one error (the audit's vacuity probe d16: the loop is not vacuous)
// Pre-registered from audit H1 (build/m4.5e2/s5/auditor-report-H1.md), before any run; probe d16_struct_member_vacuity.c as written; one error at the marked line
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct pair { int a; int b; };
int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int *r = NULL;
  struct pair *s = (struct pair *)malloc(sizeof(struct pair));
  if (s == NULL) {
    free(p);
    return -1;
  }
  s->a = 1;
  s->b = 1;
  r = &s->b;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 9;
    s->a = i;
    p[i] = 1;
    i++;
    CERASTES_CHECK(i < 0);  // <- here
  }
  free(s);
  free(p);
  return 0;
}
