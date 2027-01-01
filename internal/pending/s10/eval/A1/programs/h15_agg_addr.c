// H15: the address of a member, of an array (decay), of an element and of a row of an inner block's aggregate, read after the block
#include <cerastes.h>
#include <stddef.h>
struct S { int x; int arr[2]; };
int f(int k)
    CERASTES_REQUIRES(0 <= k && k <= 5)
{
  int *p = NULL;
  {
    struct S s = {1, {2, 3}};
    int a[2] = {4, 5};
    int m[2][2] = {{6, 7}, {8, 9}};
    if (k == 0) { p = &s.x; }
    if (k == 1) { p = s.arr; }
    if (k == 2) { p = a; }
    if (k == 3) { p = &a[1]; }
    if (k == 4) { p = m[1]; }
    if (k == 5) { p = &s.arr[1]; }
  }
  if (p != NULL) {
    return *p;
  }
  return 0;
}
int main(void)
{
  return f(0) + f(1) + f(2) + f(3) + f(4) + f(5) > 0 ? 0 : 1;
}
