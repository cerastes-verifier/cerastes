// H18b: a local structure, and the conditional nested in a second member step
#include <cerastes.h>
#include <stddef.h>
struct In { int a; int b; };
struct S { int x; struct In in; };
int main(void)
{
  struct S s = {1, {2, 3}};
  int c = 0;
  int *q = &(c ? &s : (struct S *)NULL)->in.b;
  return 0;
}
