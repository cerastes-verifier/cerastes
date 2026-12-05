// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0069 items 1 and 6 (the block atom on a structure of two integer members: each leaf's flag is a row of `fold`)
// Pre-registered from record 0069 item 1 and 6, before any run; verifies in both modes: a read predicate over a structure whose every member is an integer (one of item 1's parameter types); fold needs both members written
#include <cerastes.h>
#include <stdlib.h>

struct pair {
  int a;
  int b;
};

CERASTES_PREDICATE bool pair(struct pair *p)
{
  return cerastes_owns_block(p);
}

struct pair *create_pair(void)
    CERASTES_ENSURES(r, pair(r))
{
  struct pair *p = (struct pair *)malloc(sizeof(struct pair));
  if (p == NULL) {
    abort();
  }
  p->a = 1;
  p->b = 2;
  CERASTES_FOLD(pair(p));
  return p;
}

void pair_dispose(struct pair *p)
    CERASTES_REQUIRES(pair(p))
{
  CERASTES_UNFOLD(pair(p));
  free(p);
}

int main(void)
{
  struct pair *p = create_pair();
  pair_dispose(p);
  return 0;
}
