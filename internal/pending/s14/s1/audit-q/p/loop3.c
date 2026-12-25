#include <cerastes.h>
#include <stdlib.h>
struct record { int id; };
struct entry { CERASTES_OWNING struct entry *next; CERASTES_OWNING struct record *rec; CERASTES_OWNING int *tag; };
struct shelf { CERASTES_OWNING struct entry *entries; };
void take(struct shelf *s, struct record *r)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(r))
    CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(r)) {}
void take2(struct shelf *s, struct record *r, struct record *q)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(r) && cerastes_owns_block(q))
    CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(r) && cerastes_owns_block(q)) {}
void taki(struct shelf *s, int *t)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(t))
    CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(t)) {}
void two(struct shelf *a, struct shelf *b, struct record *r)
    CERASTES_REQUIRES(cerastes_owns_block(a) && cerastes_owns_block(b) && cerastes_owns_block(r))
    CERASTES_ENSURES(cerastes_owns_block(a) && cerastes_owns_block(b) && cerastes_owns_block(r)) {}
void lp(struct shelf *s, struct record *r)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(r))
    CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(r))
{
  struct entry *n = s->entries;
  s->entries = NULL;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && cerastes_owns_block(r))
  while (n != NULL) { struct entry *k = n->next; free(n->rec); free(n->tag); free(n); n = k; r->id = 1; }
}
