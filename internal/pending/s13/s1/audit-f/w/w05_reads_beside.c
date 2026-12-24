#include <cerastes.h>
#include <stdlib.h>
struct record { int id; };
struct entry { CERASTES_OWNING struct entry *next; CERASTES_OWNING struct record *rec; };
struct shelf { CERASTES_OWNING struct entry *entries; };
int use(struct shelf *s, struct record *r) CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_reads(*r)) CERASTES_ENSURES(x, cerastes_owns_block(s) && cerastes_reads(*r)) { (void)s; return r->id; }
