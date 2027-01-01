#include <cerastes.h>
#include <stddef.h>
struct S { int x; int y; };
int main(void)
{
  int *q = &((struct S *)NULL)->y;
  return 0;
}
