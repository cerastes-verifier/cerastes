// expect: rejected cerastes-unsupported_annotation @ L23
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_reads_param.c
// Pins: F18 (ii-b) (question 2209, M8): a reading `pure` function applied, in a loop invariant, to the address of a member of an element of a local array of structures (`get(&v[0].x)`): the address is a cell, which is no element (decisions 0062 item 4 and 0065 item 10). The same with a pointer to the structure as the parameter, (ii), is refused at the function itself (reject_pure_struct_pointer_parameter.c)
// Pre-registered (M4.8 session 2), before this file's first run: the row that the probe internal/pending/s20/f18/f18_ii_b.c draws on this session's build, both modes
#include <cerastes.h>

struct s {
  int x;
  int y;
};

CERASTES_PURE int get(int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  return *p;
}

int f(void)
{
  struct s v[3] = {{1, 2}, {3, 4}, {5, 6}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && get(&v[0].x) == 1)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
  return v[1].y;
}
