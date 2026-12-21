#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>
bool above_null(char *p)
    CERASTES_ENSURES(r, r == (NULL < p));
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  bool s = above_null(&x[0]);
  if (s) {
    return 1;
  }
  return 0;
}
