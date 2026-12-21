#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

bool le(char *p)
    CERASTES_ENSURES(r, r == (p <= cerastes_old(p)));

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  bool s = le(NULL);
  if (s) {
    return 1;
  }
  return 0;
}
