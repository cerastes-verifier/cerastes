#include <cerastes.h>
struct S { int x; int b[3]; int y; };
int f(void)
{
  struct S s = {1, {2, 3, 4}, 5};
  int *q = s.b + 4;
  (void)q;
  return 0;
}
