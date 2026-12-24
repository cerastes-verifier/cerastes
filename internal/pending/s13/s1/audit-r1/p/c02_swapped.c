#include <cerastes.h>
#include <stdlib.h>
struct record { int id; };
struct entry { CERASTES_OWNING struct entry *next; CERASTES_OWNING struct record *rec; };
struct shelf { CERASTES_OWNING struct entry *entries; };
void takes(struct shelf *s, struct record *r)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(r)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(r)) { (void)s; (void)r; }
void f(struct shelf *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->entries != NULL) CERASTES_ENSURES(cerastes_owns_block(s))
{ struct entry *h = s->entries; struct entry *m = h->next; if (m == NULL) abort();
  struct record *mr = m->rec; if (mr == NULL) abort(); mr->id = 2;
  struct record *x = (struct record *)malloc(sizeof(struct record)); if (x == NULL) abort(); x->id = 1;
  struct record *r = h->rec; h->rec = x; if (r == NULL) abort(); r->id = 7;
  takes(s, r);
  free(r);
}
