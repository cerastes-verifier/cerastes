#include <cerastes.h>
#include <stdlib.h>
struct record { int id; };
struct entry { CERASTES_OWNING struct entry *next; CERASTES_OWNING struct record *rec; };
struct shelf { CERASTES_OWNING struct entry *entries; };
CERASTES_OWNING struct record *use(struct shelf *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->entries != NULL) CERASTES_ENSURES(cerastes_owns_block(s))
{ struct entry *h = s->entries; struct entry *m = h->next; if (m == NULL) abort(); struct record *r = m->rec; if (r == NULL) abort(); r->id = 1; return r; }
