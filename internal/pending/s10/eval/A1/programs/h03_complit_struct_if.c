// H03: struct compound literal in an if's substatement
#include <cerastes.h>
struct S { int x; int y; };
int main(void)
{
  struct S *p = 0;
  int c = 1;
  if (c)
    p = &(struct S){7, 8};
  return p->x - 7;
}
