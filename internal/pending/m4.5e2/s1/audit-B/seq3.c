// audit B probe: alias and argument sequencing
#include <cerastes.h>
#include <stddef.h>

struct H {
  int *p;
};

int two(int x, int y)
    CERASTES_ENSURES(r, r == x + y);

int s8_call_args(void)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  return two(*p++, *p);
}

int s10_alias_two(void)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  int **pp = &p;
  int x = *(*pp)++ + *p;
  return x;
}

int s11_member_alias(void)
{
  int a[3] = {1, 2, 3};
  struct H s;
  s.p = a;
  int x = *s.p++ + *s.p;
  return x;
}

int s12_alias_cell(void)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  int **pp = &p;
  int **qq = &p;
  (*pp)++ == (*qq)++;
  return 0;
}
