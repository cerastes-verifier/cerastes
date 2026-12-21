#include <cerastes.h>

char *pick(char *a, char *b)
    CERASTES_ENSURES(r, (r == a || r == nullptr) && (r == b || r == nullptr));

int f()
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *s = pick(&x[1], &y[0]);
  if (s != nullptr) {
    return 1;
  }
  return 0;
}
