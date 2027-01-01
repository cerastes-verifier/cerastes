// H26: a compound literal in the first clause of a for: the for statement is its block (C23 6.8.5p5, 6.5.2.5p5); read after the loop
#include <cerastes.h>
int main(void)
{
  int *p = 0;
  int n = 0;
  CERASTES_INVARIANT(0 <= n && n <= 1)
  CERASTES_INVARIANT(cerastes_owns(*p) && *p == 7)
  CERASTES_DECREASES(1 - n)
  for (p = &(int){7}; n < 1; n++) {
  }
  return *p - 7;
}
