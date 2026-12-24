#include <cerastes.h>
#include <stdlib.h>
struct record { int id; };
struct entry { CERASTES_OWNING struct entry *next; CERASTES_OWNING struct record *rec; };
struct shelf { CERASTES_OWNING struct entry *entries; };
void takes(struct shelf *s, struct record *r)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(r)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(r)) { (void)s; (void)r; }
void takee(struct entry *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n)) { (void)n; }
/* the site is a NODE; the root of the fold is its link; the record is the node's OWN payload */
struct record *f(struct entry *e) CERASTES_REQUIRES(e == NULL || cerastes_owns_block(e))
  CERASTES_ENSURES(out, (e == NULL || cerastes_owns_block(e)) && (out == NULL || cerastes_owns_block(out)))
{ (void)e; return NULL; }
