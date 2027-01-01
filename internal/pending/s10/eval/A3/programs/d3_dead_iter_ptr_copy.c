#include <cerastes.h>
#include <stddef.h>

int main(void)
{
  int *q = NULL;
  int *r = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int x = i;
    r = q;
    q = &x;
    i = i + 1;
  }
  return 0;
}
