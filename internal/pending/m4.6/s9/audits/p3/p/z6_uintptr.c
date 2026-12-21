#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
bool same(char *a, char *b)
    CERASTES_ENSURES(r, r == ((uintptr_t)a == (uintptr_t)b));
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  bool s = same(&x[1], &y[0]); if (!s) { return 0; }
  return 1;
}
