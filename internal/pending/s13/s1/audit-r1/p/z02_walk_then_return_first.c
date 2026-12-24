#include <cerastes.h>
#include <stdlib.h>
struct record { int id; };
struct entry { CERASTES_OWNING struct entry *next; CERASTES_OWNING struct record *rec; };
void taken(struct entry *n, struct record *r)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && cerastes_owns_block(r)) CERASTES_ENSURES((n == NULL || cerastes_owns_block(n)) && cerastes_owns_block(r)) { (void)n; (void)r; }
struct record *f(struct entry *n) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
  CERASTES_ENSURES(out, (n == NULL || cerastes_owns_block(n)) && cerastes_owns_block(out))
{ struct entry *m = n; int i = 0;
  do { m = m->next; if (m == NULL) abort(); i = i + 1; } while (0);
  m->next = NULL;
  struct record *r = n->rec; if (r == NULL) abort(); r->id = i;
  return r; /*ERR*/
}
