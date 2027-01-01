// H20: (c ? s1 : s2).arr is no lvalue in C: a pointer into an object of temporary lifetime
#include <cerastes.h>
struct S { int arr[2]; };
int main(void)
{
  struct S s1 = {{0, 0}};
  struct S s2 = {{0, 0}};
  int c = 1;
  int *p = (c ? s1 : s2).arr;
  return p[0];
}
