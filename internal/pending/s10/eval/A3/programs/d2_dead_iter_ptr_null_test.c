#include <cerastes.h>
#include <stddef.h>

int main(void)
{
  int *q = NULL;
  int n = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= n && n <= i)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int x = i;
    if (q != NULL) {
      n = n + 1;
    }
    q = &x;
    i = i + 1;
  }
  return 0;
}
