// H27: a pointer into the array of a struct parameter is returned and read by the caller
#include <cerastes.h>
struct S { int x; int arr[2]; };
int *first(struct S s)
{
  int *q = s.arr;
  return q;
}
int *memb(struct S s)
{
  int *q = &s.x;
  return q;
}
int main(void)
{
  struct S s = {1, {2, 3}};
  int *p = first(s);
  int *q = memb(s);
  return *p + *q;
}
