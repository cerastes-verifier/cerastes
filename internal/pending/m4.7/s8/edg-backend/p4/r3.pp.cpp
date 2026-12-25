#include "headpp.h"
struct outer { struct holder *next; };
CERASTES_PREDICATE bool wrap(struct outer *o)
{
  return cerastes_owns_block(o) && armed(o->next) && get(o->next) == zero;
}
void use(struct outer *o) CERASTES_REQUIRES(wrap(o)) CERASTES_ENSURES(wrap(o)) {}
