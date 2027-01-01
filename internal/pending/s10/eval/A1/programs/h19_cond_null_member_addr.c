// H19: the address of a member formed through a conditional of an address and a null constant, then compared
#include <cerastes.h>
#include <stddef.h>
struct S { int x; int y; };
int f(int c)
{
  struct S s = {1, 2};
  int *q = &(c ? &s : (struct S *)NULL)->y;
  int *e = &s.y;
  return q == e;
}
int main(void)
{
  return f(0);
}
