#include "common.h"
CERASTES_LEMMA(void holds(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s))
{ int v = s->head->value; CERASTES_CHECK(v == v); })
