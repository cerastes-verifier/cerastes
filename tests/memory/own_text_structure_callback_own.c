// expect: verified
// expect: native-ok
// mode: c23
// c-only: C++ refuses `cerastes_owns(*w)` while the structure is incomplete (question 1019)
// Pins: question 1718 (record 0076, "Amended by S18", item 27): the same all in one .c file: this file's own contract type owns its own structure
#include <cerastes.h>
#include "headers/own_text_structure_any.h"

int any_value(void)
{
  return 1;
}

struct node;
typedef void node_fn(struct node *n)
    CERASTES_REQUIRES(cerastes_owns(*n))
    CERASTES_ENSURES(cerastes_owns(*n));

struct node {
  int value;
  node_fn *visit;
};

static void set_two(struct node *n)
    CERASTES_REQUIRES(cerastes_owns(*n))
    CERASTES_ENSURES(cerastes_owns(*n))
{
  n->value = 2;
}

int main(void)
{
  [[maybe_unused]] struct node v = {0, set_two};
  CERASTES_CHECK(v.visit == set_two);
  return 0;
}
