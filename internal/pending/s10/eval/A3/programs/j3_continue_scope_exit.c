#include <cerastes.h>
#include <stddef.h>

int main(void)
{
  int *q = NULL;
  int r = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (q != NULL) {
      r = *q;
    }
    int x = 5;
    q = &x;
    i = i + 1;
    if (i == 1) {
      continue;
    }
    q = NULL;
  }
  return r;
}
