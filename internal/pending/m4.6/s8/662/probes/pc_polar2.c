// probe: the caller derives the model's answer for two distinct objects (adjacent or not, C may say true)
#include <cerastes.h>
#include <stdbool.h>

bool same(char *a, char *b)
    CERASTES_ENSURES(r, r == 1 || a != b) CERASTES_ENSURES(r, r == 0 || a == b);

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  bool s = same(&x[1], &y[0]);
  if (s) {
    return 1;
  }
  return 0;
}
