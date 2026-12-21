#include <cerastes.h>
char *up(char *p)
    CERASTES_REQUIRES(cerastes::reads_range(p, 2))
    CERASTES_ENSURES(r, cerastes::reads_range(p, 2) && r < p + 2);

int f()
    CERASTES_ENSURES(r, r == 0)
{
  char b[2] = {0, 0};
  char *q = up(b);
  if (q == nullptr) {
    return 1;
  }
  return 0;
}
