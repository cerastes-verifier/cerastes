// H20: (s1 = s2).arr is no lvalue in C: a pointer into an object of temporary lifetime; in C++ it is s1's array
#include <cerastes.h>
struct S { int arr[2]; };
int main(void)
{
  struct S s1 = {{1, 1}};
  struct S s2 = {{0, 0}};
  int *p = (s1 = s2).arr;
  return p[0];
}
