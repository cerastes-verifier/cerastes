#include <cerastes.h>
#include <stddef.h>

int main(void)
{
  int *q = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    {
      int x = 5;
      q = &x;
      switch (i) {
      case 1:
        goto out;
      default:
        break;
      }
      q = NULL;
    }
    i = i + 1;
  }
out:
  if (q != NULL) {
    return *q;
  }
  return 0;
}
