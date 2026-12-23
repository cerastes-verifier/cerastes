#include <cerastes.h>
#include <stdlib.h>
int main(void)
{
  const char *s = "abc";
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (s[0] == 'a' && i == 2) {
      return 1;
    }
    i++;
  }
  return 0;
}
