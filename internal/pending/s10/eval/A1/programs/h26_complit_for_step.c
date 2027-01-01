// H26: a compound literal in the third clause of a for; read after the loop
#include <cerastes.h>
int main(void)
{
  int x = 7;
  int *p = &x;
  int n = 0;
  CERASTES_INVARIANT(0 <= n && n <= 1)
  CERASTES_INVARIANT(cerastes_owns(*p) && *p == 7)
  CERASTES_DECREASES(1 - n)
  for (; n < 1; n++, p = &(int){7}) {
  }
  return *p - 7;
}
