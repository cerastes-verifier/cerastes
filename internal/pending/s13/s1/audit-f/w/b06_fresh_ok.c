#include <cerastes.h>
#include <stdlib.h>
struct record { int id; };
struct entry { CERASTES_OWNING struct entry *next; CERASTES_OWNING struct record *rec; };
struct shelf { CERASTES_OWNING struct entry *entries; };
void takes(struct shelf *s, struct record *r)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(r)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(r)) { (void)s; (void)r; }
void takee(struct entry *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n)) { (void)n; }
struct record *f(struct shelf *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->entries != NULL)
  CERASTES_ENSURES(out, cerastes_owns_block(s) && cerastes_owns_block(out))
{ struct entry *h = s->entries; struct entry *m = h->next; if (m == NULL) abort();
  m->rec = m->rec;
  struct record *r = (struct record *)malloc(sizeof(struct record)); if (r == NULL) abort();
  r->id = 1;
  return r;
}
