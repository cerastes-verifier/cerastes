// audit B probe: updates in loop conditions, for steps, do-while conditions and switch heads; each should fail its postcondition
#include <cerastes.h>
#include <stddef.h>

int d1_do_while(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && p == &a[i])
  CERASTES_DECREASES(2 - i)
  do {
    i++;
  } while (p++ != &a[1]);
  return (int)(p - a);
}

int d2_for_step(void)
    CERASTES_ENSURES(r, r == 5)
{
  int a[3] = {1, 2, 3};
  int s = 0;
  int i = 0;
  int *p = a;
  CERASTES_INVARIANT(0 <= i && i <= 3 && p == &a[i] && s == (i >= 1 ? 1 : 0) + (i >= 2 ? 2 : 0) + (i >= 3 ? 3 : 0))
  CERASTES_DECREASES(3 - i)
  for (; i < 3; p++) {
    s += *p;
    i++;
  }
  return s;
}

int d3_switch(void)
    CERASTES_ENSURES(r, r == 10)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  int k = 0;
  switch (*p++) {
    case 1:
      k = 10 * *p;
      break;
    default:
      k = 0;
      break;
  }
  return k;
}
