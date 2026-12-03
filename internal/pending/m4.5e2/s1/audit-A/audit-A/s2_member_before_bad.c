#include <cerastes.h>
struct S { int x; int b[3]; int y; };
int f(void)
{
  struct S s = {1, {2, 3, 4}, 5};
  return *(s.b - 1);
}
