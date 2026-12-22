// expect: error check @ L38
// mode: c23, c++20
// twin: tests/memory/heap_array_loop_struct_member_ptr_unit.c
// Pins: 0065 item 19a (S11 Part A): twin of heap_array_loop_struct_member_ptr_unit.c: the loop writes 9 into `s->b`, so the claim that it is still 1 after the loop is false: `check`, one error
// Pre-registered from .claude/plans/s11-loop-places.md section 3 (Part A), before any run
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
    *r = 9;
    i++;
  }
  CERASTES_CHECK(s->b == 1);  // <- here
  free(s);
  return 0;
}
