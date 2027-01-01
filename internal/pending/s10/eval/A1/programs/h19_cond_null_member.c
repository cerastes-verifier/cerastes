// H19: a member read through a conditional of an address and a null constant
#include <cerastes.h>
#include <stddef.h>
struct S { int x; int y; };
int f(int c)
{
  struct S s = {1, 2};
  return (c ? &s : (struct S *)NULL)->y;
}
int main(void)
{
  return f(0);
}
