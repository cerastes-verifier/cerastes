// expect: error check @ L45
// mode: c23, c++20
// twin: tests/memory/heldgroup_loop_literal_ten_calls.c
// Pins: the ten calls add ten, five per iteration
// Pre-registered (M4.8) for the joined tree, before its first run there
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

void look(const char *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
    CERASTES_ENSURES(cerastes_reads(*s));

void bump(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p < 1000)
    CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p) + 1)
{
  *p += 1;
}

int main(void)
{
  const char *c = "abc";
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  *p = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_owns(*p) && *p == 5 * i)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    bump(p);
    look(c);
    bump(p);
    look(c);
    bump(p);
    look(c);
    bump(p);
    look(c);
    bump(p);
    look(c);
    i = i + 1;
  }
  CERASTES_CHECK(*p == 14 && c[0] == 'a');  // <- here
  free(p);
  return 0;
}
