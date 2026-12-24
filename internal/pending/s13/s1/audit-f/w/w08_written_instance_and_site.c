#include <cerastes.h>
#include <stdlib.h>
struct record { int id; };
struct entry { CERASTES_OWNING struct entry *next; CERASTES_OWNING struct record *rec; };
struct record *use(struct entry *n) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL) CERASTES_ENSURES(r, (n == NULL || cerastes_owns_block(n)) && cerastes_owns_block(r))
{ struct entry *m = n->next; if (m == NULL) abort(); struct record *r = m->rec; if (r == NULL) abort(); r->id = 1; return r; }
