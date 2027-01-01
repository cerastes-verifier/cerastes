// H04: a compound literal of a loop body is read in the next iteration (its lifetime ended with the body's block, C23 6.8.5p5)
#include <cerastes.h>
int main(void)
{
  int *p = 0;
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && s == 0)
  CERASTES_INVARIANT(i == 0 ? p == 0 : cerastes_owns(*p) && *p == 0)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    if (p != 0) {
      s += *p;
    }
    p = &(int){0};
    i++;
  }
  return s;
}
