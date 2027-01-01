#include <cerastes.h>
#include <limits.h>

int main(void)
{
  int i;
  int n = 0;
  CERASTES_INVARIANT(INT_MAX - 5 <= i && 0 <= n && n <= 10)
  CERASTES_DECREASES(INT_MAX - i)
  for (i = INT_MAX - 5; i < INT_MAX; i += 2) {
    if (n < 10) {
      n = n + 1;
      continue;
    }
  }
  return 0;
}
