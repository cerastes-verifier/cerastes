// expect: rejected cerastes-predicate @ L17
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_member_heap.c
// Pins: O3: a predicate over a structure with a table member
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop_fn(int);

struct tab
{
  unop_fn *h[2];
};

CERASTES_PREDICATE bool boxed(struct tab *s)  // <- here
{
  return cerastes_owns_block(s);
}

void use(struct tab *s)
    CERASTES_REQUIRES(boxed(s))
{
  (void)s;
}
