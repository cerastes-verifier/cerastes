#include <cerastes.h>
struct S { int x; int y; };
struct S gs;
int f(void)
{
  return &gs.x < &gs.y;
}
