// H17: the condition of a do-while uses the value of a pointer to the body's local (no access)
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
  } while (p == 0);
  return n;
}
