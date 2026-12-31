#include <cerastes.h>
#include <stdlib.h>
#include <string.h>
int f(void) CERASTES_ENSURES(r, r == 1)
{
  char b[4] = "abc";
  return strlen(b) == 3 ? 1 : 1;
}
