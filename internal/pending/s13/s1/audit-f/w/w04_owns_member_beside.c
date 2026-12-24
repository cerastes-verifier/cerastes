#include <cerastes.h>
#include <stdlib.h>
struct record { int id; };
struct entry { CERASTES_OWNING struct entry *next; CERASTES_OWNING struct record *rec; };
struct shelf { CERASTES_OWNING struct entry *entries; };
void use(struct shelf *s, struct record *r) CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns(*r)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns(*r)) { (void)s; r->id = 1; }
