#include <cerastes.h>
struct P { int x; int y; };
int f(void)
{
  struct P v[2] = {{0, 0}, {0, 0}};
  struct P *q = v + 1;
  return (q - 1)->x + (v[0].x = 5);
}
