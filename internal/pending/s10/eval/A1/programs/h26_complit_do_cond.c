// H26: a compound literal in the condition of a do-while; read after the loop
#include <cerastes.h>
int main(void)
{
  int *p = 0;
  int n = 0;
  CERASTES_INVARIANT(n == 0)
  CERASTES_DECREASES(1 - n)
  do {
  } while ((p = &(int){7}) == 0);
  return *p - 7;
}
