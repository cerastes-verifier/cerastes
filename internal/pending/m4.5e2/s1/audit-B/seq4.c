// audit B probe: an alias of the stepped cell read in the same expression (needs the runtime unsequenced row)
#include <cerastes.h>
#include <stddef.h>

int s10_alias_two(void)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  int **pp = &p;
  int x = *(*pp)++ + *p;
  return x;
}

int s13_alias_two_cells(void)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  int **pp = &p;
  int **qq = &p;
  int x = *(*pp)++ + *(*qq)++;
  return x;
}
