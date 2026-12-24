#include <cerastes.h>
#include <stdlib.h>
struct record { int id; };
struct entry { CERASTES_OWNING struct entry *next; CERASTES_OWNING struct record *rec; };
struct shelf { CERASTES_OWNING struct entry *entries; };
void takes(struct shelf *s, struct record *r)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(r)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(r)) { (void)s; (void)r; }
struct wrap { CERASTES_OWNING struct record *own; int z; };
void takew(struct shelf *s, struct wrap *w)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(w)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(w)) { (void)s; (void)w; }
struct wrap *f(struct shelf *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->entries != NULL) CERASTES_ENSURES(out, cerastes_owns_block(s) && cerastes_owns_block(out))
{ struct entry *h = s->entries; struct entry *m = h->next; if (m == NULL) abort();
  struct record *mr = m->rec; if (mr == NULL) abort(); mr->id = 2;
  struct wrap *w = (struct wrap *)malloc(sizeof(struct wrap)); if (w == NULL) abort(); w->z = 1;
  w->own = h->rec;
  return w; /*ERR*/
}
