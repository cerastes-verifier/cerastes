#include <cerastes.h>

int main(void)
{
  int i = 0;
  int n = 0;
  CERASTES_INVARIANT(i == 0 && n == 0)
  CERASTES_DECREASES(3 - i)
  while (i < 3 ? i++ : 0) {
    n = n + 1;
  }
  CERASTES_CHECK(i == 0 && n == 0);
  return 0;
}
// RIGHT: i == 1 && n == 0
// WRONG: i == 0 && n == 0
