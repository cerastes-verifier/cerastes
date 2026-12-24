#include <cerastes.h>
#include <stdlib.h>
struct record { int id; };
struct entry { CERASTES_OWNING struct entry *next; CERASTES_OWNING struct record *rec; };
struct shelf { CERASTES_OWNING struct entry *entries; };
void takes(struct shelf *s, struct record *r)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(r)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(r)) { (void)s; (void)r; }
struct record *f(struct shelf *s, int c) CERASTES_REQUIRES(cerastes_owns_block(s) && s->entries != NULL) CERASTES_ENSURES(out, cerastes_owns_block(s) && cerastes_owns_block(out))
{ struct entry *h = s->entries; struct entry *m = h->next; if (m == NULL) abort();
  struct record *mr = m->rec; if (mr == NULL) abort(); mr->id = 2;
  struct record *x = (struct record *)malloc(sizeof(struct record)); if (x == NULL) abort(); x->id = 1;
  if (c) { free(x); x = h->rec; if (x == NULL) abort(); }
  return x; /*ERR*/
}
