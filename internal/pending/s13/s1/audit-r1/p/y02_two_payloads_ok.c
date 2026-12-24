#include <cerastes.h>
#include <stdlib.h>
struct record { int id; };
struct entry { CERASTES_OWNING struct entry *next; CERASTES_OWNING struct record *a; CERASTES_OWNING struct record *b; };
struct shelf { CERASTES_OWNING struct entry *entries; };
void takes(struct shelf *s, struct record *r)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(r)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(r)) { (void)s; (void)r; }
void f(struct shelf *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->entries != NULL)
{ struct entry *h = s->entries; struct entry *m = h->next; if (m == NULL) abort();
  m->next = NULL;
  struct record *r = h->b; if (r == NULL) abort(); r->id = 1; h->b = NULL;
  takes(s, r);
  abort();
}
