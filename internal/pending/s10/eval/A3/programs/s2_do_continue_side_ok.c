#include <cerastes.h>

int main(void)
{
  int i = 0;
  int s = 0;
  int *pi = &i;
  CERASTES_INVARIANT(0 <= i && i <= 2 && ((i == 0 && s == 0) || (i == 1 && s == 1) || (i == 2 && s == 1)))
  CERASTES_DECREASES(3 - i)
  do {
    if (*pi == 1) {
      continue;
    }
    s = s + 1;
  } while (++*pi < 3);
  CERASTES_CHECK(s == 2 && i == 3);
  return 0;
}
// RIGHT: s == 2 && i == 3
// WRONG: s == 3 && i == 3
