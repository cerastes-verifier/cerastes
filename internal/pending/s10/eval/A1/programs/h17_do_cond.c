// H17: the condition of a do-while reads the body's local through a pointer; the body's block has ended there (C23 6.8.5p5, 6.2.4p6)
#include <cerastes.h>
int main(void)
{
  int *p = 0;
  int n = 0;
  CERASTES_INVARIANT(n == 0)
  CERASTES_DECREASES(1 - n)
  do {
    int x = 1;
    p = &x;
  } while (*p != 1);
  return n;
}
