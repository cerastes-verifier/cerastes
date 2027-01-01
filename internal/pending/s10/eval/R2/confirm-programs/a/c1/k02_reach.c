#include <cerastes.h>
#include <stddef.h>
struct S { int x; int y; };
static struct S gs = {1, 2};
int main(void)
{
  int c = 0;
  int *q = &(c ? &gs : (struct S *)NULL)->y;
  CERASTES_CHECK(c == 1);
  return 0;
}
