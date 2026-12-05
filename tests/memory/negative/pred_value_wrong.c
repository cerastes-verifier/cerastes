// expect: error check @ L27
// mode: c23, c++20
// twin: tests/memory/pred_value_kept.c
// Pins: 0069 item 3: the value the instance holds is the one written before `fold`; a claim about another value fails at the `check`
// Pre-registered from record 0069 item 3 and 6, before any run; one error: `check` at the false claim (the value after `fold` and `unfold` is 7, not 8)
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

int main(void)
{
  struct cell *c = (struct cell *)malloc(sizeof(struct cell));
  if (c == NULL) {
    abort();
  }
  c->x = 7;
  CERASTES_FOLD(cell(c));
  CERASTES_UNFOLD(cell(c));
  CERASTES_CHECK(c->x == 8);  // <- here
  free(c);
  return 0;
}
