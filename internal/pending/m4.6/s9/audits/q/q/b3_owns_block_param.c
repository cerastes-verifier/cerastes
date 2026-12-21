#include <cerastes.h>
#include <stdlib.h>

struct N {
  int v;
};

void use(struct N *n)
    CERASTES_REQUIRES(cerastes_owns_block(n))
    CERASTES_ENSURES(cerastes_owns_block(n) && n->v == 1)
{
  n->v = 1;
}

void f(struct N *n)
    CERASTES_REQUIRES(cerastes_owns_block(n))
    CERASTES_ENSURES(cerastes_owns_block(n) && n->v == 1)
{
  char c = "abc"[0];
  (void)c;
  use(n);
}

void g(struct N *n)
    CERASTES_REQUIRES(cerastes_owns_block(n))
{
  char c = "abc"[1];
  (void)c;
  free(n);
}

int main(void)
{
  return 0;
}
