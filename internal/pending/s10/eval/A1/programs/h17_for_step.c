// H17: the step of a for reads the body's local through a pointer after the body's block ended
#include <cerastes.h>
int main(void)
{
  int *p = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1)
  CERASTES_DECREASES(1 - i)
  for (i = 0; i < 1; i += *p) {
    int x = 1;
    p = &x;
  }
  return i - 1;
}
