#include <cerastes.h>
#include <stdlib.h>
struct record { int id; };
struct entry { CERASTES_OWNING struct entry *next; CERASTES_OWNING struct record *rec; };
struct shelf { CERASTES_OWNING struct entry *entries; };
void takes(struct shelf *s, struct record *r)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(r)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(r)) { (void)s; (void)r; }
struct entry2 { CERASTES_OWNING struct record *rec; int z; CERASTES_OWNING struct entry2 *nx; };
struct shelf2 { CERASTES_OWNING struct entry2 *top; };
void take3(struct shelf *s, struct shelf2 *t, struct record *r)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(t) && cerastes_owns_block(r)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(t) && cerastes_owns_block(r)) { (void)s; (void)t; (void)r; }
void f(struct shelf *s, struct shelf2 *t) CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(t) && s->entries != NULL && t->top != NULL) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(t))
{ struct entry *h = s->entries; struct entry *m = h->next; if (m == NULL) abort();
  struct record *mr = m->rec; if (mr == NULL) abort(); mr->id = 2;
  struct entry2 *g = t->top; struct record *r = g->rec; if (r == NULL) abort(); r->id = 1; g->rec = NULL; g->z = 3;
  take3(s, t, r);
  free(r);
}
