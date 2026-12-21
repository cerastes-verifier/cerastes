#include <stdlib.h>
struct leaf { char *x; };
struct mid { struct leaf *b; };
void swap_in(struct mid *a, struct leaf *n)
{
  if (a->b->x != n->x)
    abort();
  a->b = n;           /* stores that very pointer; writes nothing else */
}
