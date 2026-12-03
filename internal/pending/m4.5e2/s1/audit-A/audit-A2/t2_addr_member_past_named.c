#include <cerastes.h>
struct P { int x; int y; };
int *g(int *q)
{
  return q;
}
int f(void)
{
  struct P v[2] = {{1, 2}, {3, 4}};
  int *q = g(&(v + 2)->y);
  return q != 0;
}
