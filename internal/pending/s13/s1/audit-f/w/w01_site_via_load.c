#include <cerastes.h>
#include <stdlib.h>
struct record { int id; };
struct entry { CERASTES_OWNING struct entry *next; CERASTES_OWNING struct record *rec; };
struct shelf { CERASTES_OWNING struct entry *entries; struct record *cur; };
void use(struct shelf *s) CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(s->cur)) CERASTES_ENSURES(cerastes_owns_block(s)) { (void)s; abort(); }
