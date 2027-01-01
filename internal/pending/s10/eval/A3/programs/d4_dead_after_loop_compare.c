#include <cerastes.h>
#include <stddef.h>

int main(void)
{
  int *q = NULL;
  int y = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int x = i;
    q = &x;
    i = i + 1;
  }
  if (q == &y) {
    return 1;
  }
  return 0;
}
