#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  const char *a = "abc";
  const char *b = "abc";
  if (a == b) {
    return 1;
  }
  return 0;
}
