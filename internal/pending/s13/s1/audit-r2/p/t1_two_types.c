#include "common.h"
struct item { int k; CERASTES_OWNING struct item *succ; };
struct queue { CERASTES_OWNING struct item *front; };
struct rec { int id; };
void drop(struct stack *s, struct queue *o) CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(o)) CERASTES_ENSURES(cerastes_owns_block(o))
{ free(s); }
void with_rec(struct stack *s, struct rec *r) CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(r)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(r))
{ r->id = 1; if (s->head != NULL) s->head->value = 2; }
