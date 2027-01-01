// H20: the array member of a struct result decays to a pointer into an object of temporary lifetime (C23 6.2.4p8); read after the full expression
#include <cerastes.h>
struct S { int arr[2]; };
struct S mk(void)
    CERASTES_ENSURES(r, r.arr[0] == 0 && r.arr[1] == 0)
{
  struct S s = {{0, 0}};
  return s;
}
int main(void)
{
  int *p = mk().arr;
  return p[0];
}
