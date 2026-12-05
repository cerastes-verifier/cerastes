// expect: error uninitialized @ L27
// mode: c23, c++20
// twin: tests/memory/pred_struct_two_members.c
// Pins: 0069 item 6: each leaf's flag is a row of `fold`
// Pre-registered from record 0069 item 1 and 6, before any run; one error: `uninitialized` at the `fold`: `p->b` has no value (`p->a` has)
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
  CERASTES_FOLD(pair(p));  // <- here
  return p;
}
