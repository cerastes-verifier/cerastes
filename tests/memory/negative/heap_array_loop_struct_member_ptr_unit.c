// expect: error permission @ L35
// mode: c23, c++20
// twin: tests/memory/heap_array_loop_struct_member_ptr.c
// Pins: 0065 item 19 (H1 audit issue 2, PINNED not fixed): a false alarm, record 0065 item 19 (the loop place in a unit that allocates arrays of the type), M8: the function `f` verifies alone (audit probe d15b), but in a unit where an unrelated function `g` allocates `n * sizeof(int)` the loop's place for a pointer into a heap structure's `int` member (`r = &s->b`, the structure pointer `s` not named in the loop) is lost, and the store `*r = 9` is reported `permission` on a correct program (fail closed). The workaround is the positive twin: name the structure pointer in the loop (probe d16). When M8 gives such a pointer a loop place this test is re-expected (it then verifies) by that session
// Pre-registered from audit H1 (build/m4.5e2/s5/auditor-report-H1.md), before any run; probe d15c_struct_member_ptr_array_unit.c: `permission` at the store in the loop, one error; UNSURE: none (the report is today's output)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct pair { int a; int b; };
int g(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}
int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  int *r = NULL;
  struct pair *s = (struct pair *)malloc(sizeof(struct pair));
  if (s == NULL) {
    return -1;
  }
  s->a = 1;
  s->b = 1;
  r = &s->b;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 9;  // <- here
    i++;
  }
  free(s);
  return 0;
}
