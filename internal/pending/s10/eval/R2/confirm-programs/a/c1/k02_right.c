#include <cerastes.h>
#include <stddef.h>
struct S { int x; int y; };
static struct S gs = {1, 2};
int main(void)
{
  int c = 1;
  int *q = &(c ? &gs : (struct S *)NULL)->y;
  CERASTES_CHECK(c == 1 && *q == 2);
  return 0;
}
