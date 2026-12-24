#include <cerastes.h>
#include <stdlib.h>
struct record { int id; };
struct entry { CERASTES_OWNING struct entry *next; CERASTES_OWNING struct record *rec; };
struct shelf { CERASTES_OWNING struct entry *entries; };
struct box { int a; struct record *r; };
[[cerastes::predicate]] bool boxed(struct box *b) { return cerastes_owns_block(b) && cerastes_owns_block(b->r); }
void use(struct shelf *s, struct box *b) CERASTES_REQUIRES(cerastes_owns_block(s) && boxed(b)) CERASTES_ENSURES(cerastes_owns_block(s) && boxed(b)) { (void)s; (void)b; }
