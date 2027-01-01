// H34: continue inside a switch inside a loop: the switch body's and the loop body's locals end; their addresses are used after the loop
#include <cerastes.h>
#include <stddef.h>
int f(int c)
    CERASTES_REQUIRES(c == 0)
{
  int *p = NULL;
  int *q = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1)
  CERASTES_INVARIANT(i == 0 ? (p == NULL && q == NULL) : (p != NULL && q != NULL))
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    int a = 1;
    q = &a;
    i++;
    switch (c) {
      case 0: {
        int b = 2;
        p = &b;
        continue;
      }
      default:
        break;
    }
    p = NULL;
  }
  int r = 0;
  if (p != NULL) {
    r = *p + *q;
  }
  return r;
}
int main(void)
{
  return f(0) - 3;
}
