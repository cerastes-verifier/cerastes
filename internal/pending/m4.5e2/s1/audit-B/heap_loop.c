// audit B probe: trap 9, a pointer a loop steps in a heap program (the automatic WF conjunct)
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

int h1_ok(void)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int *q = p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && q == &p[i])
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    q++;
    i++;
  }
  free(p);
  return 0;
}

int h2_too_far(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int *q = p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    q++;
    i++;
  }
  free(p);
  return 0;
}

int h3_free_stepped(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1)
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    p++;
    i++;
  }
  free(p);
  return 0;
}
