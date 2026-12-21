#include <cerastes.h>
#include <stdbool.h>

extern char *g;
char *get(char *a)
    CERASTES_ENSURES(r, r == g && r == a);

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char *s = get(&x[1]);
  return 1;
}
