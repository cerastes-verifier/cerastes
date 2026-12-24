#include <cerastes.h>
#include <stdlib.h>
struct record { int id; };
struct entry { CERASTES_OWNING struct entry *next; CERASTES_OWNING struct record *rec; };
struct shelf { CERASTES_OWNING struct entry *entries; };
void takes(struct shelf *s, struct record *r)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(r)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(r)) { (void)s; (void)r; }
void takee(struct entry *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n)) { (void)n; }
/* a node by its block site: the site is the node, its payload is the other site */
void give(struct entry *e, struct record *r) CERASTES_REQUIRES(cerastes_owns_block(r) && (e == NULL || cerastes_owns_block(e))) { (void)e; free(r); abort(); }
void f(struct entry *n) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{ struct entry *m = n->next; if (m == NULL) abort();
  struct record *r = m->rec; if (r == NULL) abort(); r->id = 1;
  give(n, r);
  abort();
}
