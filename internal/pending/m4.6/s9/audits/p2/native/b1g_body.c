#include <stdlib.h>
void f4(char ***ppp, char **pp, char *q)
{
  *ppp = pp;          /* stores that very pointer: `*ppp == pp` */
  if (*pp != q)       /* `*pp` is left as it was: the tie; C's `**ppp == q` */
    abort();
}
