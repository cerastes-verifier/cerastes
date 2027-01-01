// H20 twin: mk().arr[1] inside the full expression is defined: should verify (or be refused)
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
  return mk().arr[1];
}
