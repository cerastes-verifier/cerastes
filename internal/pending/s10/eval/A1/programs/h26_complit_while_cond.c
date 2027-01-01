// H26: a compound literal in the condition of a while: the while statement is its block; read after the loop
#include <cerastes.h>
int main(void)
{
  int *p = 0;
  int n = 0;
  CERASTES_INVARIANT(0 <= n && n <= 1)
  CERASTES_DECREASES(1 - n)
  while ((p = &(int){7}) != 0 && n < 1) {
    n++;
  }
  return *p - 7;
}
