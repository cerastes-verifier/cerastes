#include <stdlib.h>
void f3(char ***ppp, char **pp, char *a, char *b)
{
  *ppp = pp;          /* `*ppp == pp`: stores that very pointer */
  if (a != b)
    abort();
  *pp = b;            /* `*pp == b`: stores that very pointer; C's `**ppp == a` holds too */
}
