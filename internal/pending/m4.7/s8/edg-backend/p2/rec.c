#include <cerastes.h>
#include <stddef.h>

typedef void K(void);
struct s { K *cb; };
K *g;

static void f(void)
{
  K *p = g;
  if (p != NULL) {
    p();
  }
}

CERASTES_PREDICATE bool is_f(struct s *h) { return cerastes_owns_block(h) && h->cb == f; }

void use(struct s *h)
    CERASTES_REQUIRES(is_f(h))
    CERASTES_ENSURES(is_f(h))
{
}
