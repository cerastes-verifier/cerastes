#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

char *mk(char **pp)
    CERASTES_ENSURES(r, cerastes_owns(*pp) && r == *pp);

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char *p = NULL;
  char *q = mk(&p);
  return 0;
}
