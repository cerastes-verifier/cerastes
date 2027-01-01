// H11: the function designator beside an argument: `tab[i++](i)` (unsequenced in C)
#include <cerastes.h>
int id(int v)
    CERASTES_ENSURES(r, r == v)
{
  return v;
}
int main(void)
{
  int (*tab[2])(int) = {id, id};
  int i = 0;
  int r = tab[i++](i);
  return r - 1;
}
