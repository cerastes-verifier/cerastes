#include <stdlib.h>
#define size_t unsigned char
#include <vlibc/stdlib.h>
#undef size_t
#include <cerastes.h>
int f(void) CERASTES_ENSURES(r, r == 1)
{
  char *p = vlibc_malloc(300);
  if (p == NULL) { return 1; }
  p[299] = 7;
  int v = p[299] == 7;
  vlibc_free(p);
  return v;
}
