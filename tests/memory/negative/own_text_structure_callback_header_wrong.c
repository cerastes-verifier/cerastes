// expect: error check @ L19
// mode: c23
// c-only: C++ refuses `cerastes_owns(*w)` while the structure is incomplete (question 1019)
// twin: tests/memory/own_text_structure_callback_header.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): `node_run`'s contract keeps the member `visit` and says nothing of `value`
#include "../headers/own_text_structure_callback.h"

static void set_two(struct node *n)
    CERASTES_REQUIRES(cerastes_owns(*n))
    CERASTES_ENSURES(cerastes_owns(*n))
{
  n->value = 2;
}

int main(void)
{
  struct node v = {0, set_two};
  node_run(&v);
  CERASTES_CHECK(v.value == 1);  // <- here
  return 0;
}
