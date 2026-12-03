#include <cerastes.h>
struct S { int x; int b[2]; };
int f(void)
{
  struct S s = {0, {0, 0}};
  int *q = s.b + 1;
  return *(q - 1) + (s.b[0] = 5);
}
