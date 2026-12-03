#include <cerastes.h>
struct S { int x; int b[3]; };
int t1(void)
{
  struct S s = {0, {1, 2, 3}};
  if (s.b + 1) {
    return 1;
  }
  return 0;
}
