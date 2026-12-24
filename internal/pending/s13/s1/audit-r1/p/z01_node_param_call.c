#include <cerastes.h>
#include <stdlib.h>
struct record { int id; };
struct entry { CERASTES_OWNING struct entry *next; CERASTES_OWNING struct record *rec; };
void taken(struct entry *n, struct record *r)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && cerastes_owns_block(r)) CERASTES_ENSURES((n == NULL || cerastes_owns_block(n)) && cerastes_owns_block(r)) { (void)n; (void)r; }
void f(struct entry *n) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{ struct entry *m = n->next; if (m == NULL) abort(); m->next = NULL;
  struct record *r = n->rec; if (r == NULL) abort(); r->id = 1;
  taken(n, r); /*ERR*/
  abort();
}
