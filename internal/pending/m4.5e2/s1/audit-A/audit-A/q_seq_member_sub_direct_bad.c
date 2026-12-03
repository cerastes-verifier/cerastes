#include <cerastes.h>
struct S { int x; int b[2]; };
int f(void)
{
  struct S s = {0, {0, 0}};
  int n = -1;
  return *(s.b - n) + (s.b[1] = 5);
}
