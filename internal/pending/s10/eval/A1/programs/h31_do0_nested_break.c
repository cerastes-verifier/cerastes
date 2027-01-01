// H31: break out of a block nested in do { } while (0), inside a loop body that holds a cell of its own
#include <cerastes.h>
int f(int c)
    CERASTES_REQUIRES(c == 1)
{
  int *p = 0;
  int *q = 0;
  int i = 0;
  CERASTES_INVARIANT(i == 0 && p == 0 && q == 0)
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    int a = 2;
    q = &a;
    do {
      int x = 1;
      {
        int y = 3;
        p = &y;
        if (c != 0) {
          break;
        }
      }
      p = &x;
    } while (0);
    if (c != 0) {
      break;
    }
    i++;
    p = 0;
    q = 0;
  }
  if (p != 0 && q != 0) {
    return *p + *q;
  }
  return 0;
}
int main(void)
{
  return f(1) - 5;
}
