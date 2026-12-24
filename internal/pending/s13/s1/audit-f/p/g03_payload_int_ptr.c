#include <cerastes.h>
#include <stdlib.h>
struct cell { CERASTES_OWNING struct cell *next; CERASTES_OWNING int *data; };
struct box { CERASTES_OWNING struct cell *head; };
void seti(struct box *s, int *p) CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(p)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(p)) { *p = 1; (void)s; }
void f(struct box *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
{ struct cell *h = s->head; struct cell *m = h->next; if (m == NULL) abort();
  int *d = m->data; if (d == NULL) abort();
  *d = 4;
  seti(s, d);
  abort();
}
int *g(struct box *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
  CERASTES_ENSURES(out, cerastes_owns_block(s) && cerastes_owns_block(out) && *out == 4)
{ struct cell *h = s->head; struct cell *m = h->next; if (m == NULL) abort();
  int *d = m->data; if (d == NULL) abort();
  *d = 4;
  return d;
}
