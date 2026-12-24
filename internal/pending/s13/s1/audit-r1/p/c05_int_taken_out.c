#include <cerastes.h>
#include <stdlib.h>
struct cell { CERASTES_OWNING struct cell *next; CERASTES_OWNING int *data; };
struct box { CERASTES_OWNING struct cell *head; };
int *g(struct box *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
  CERASTES_ENSURES(out, cerastes_owns_block(s) && cerastes_owns_block(out) && *out == 4)
{ struct cell *h = s->head; struct cell *m = h->next; if (m == NULL) abort();
  int *e = m->data; if (e == NULL) abort(); *e = 2; int *d = h->data; if (d == NULL) abort();
  *d = 4; h->data = NULL;
  return d;
}
