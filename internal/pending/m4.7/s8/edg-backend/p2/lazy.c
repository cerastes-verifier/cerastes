/* the predicate is named only as a nested instance: read by finish_predicates; its f does not satisfy K */
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int K(int x) CERASTES_ENSURES(r, r > x);

struct inner {
  K *cb;
};
struct outer {
  struct inner *next;
};

static int bad(int x)
{
  return x;
}

CERASTES_PREDICATE bool is_bad(struct inner *h)
{
  return cerastes_owns_block(h) && h->cb == bad;
}

CERASTES_PREDICATE bool wrap(struct outer *o)
{
  return cerastes_owns_block(o) && is_bad(o->next);
}

int main(void)
{
  struct outer *none = NULL;
  (void)none;
  return 0;
}

void use(struct outer *o)
    CERASTES_REQUIRES(wrap(o))
    CERASTES_ENSURES(wrap(o))
{
}
