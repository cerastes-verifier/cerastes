// expect: error check @ L15
// mode: c23, c++20
// twin: tests/memory/own_text_structure_member_cell.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): the check of the member that this body has just written is inverted
#include <stddef.h>
#include "../headers/own_text_structure_member_cell.h"

struct widget {
  int n;
};

void node_clear(struct node *n)
{
  n->payload = NULL;
  CERASTES_CHECK(n->payload != NULL);  // <- here
}

int main(void)
{
  struct widget w = {0};
  struct node v = {&w};
  node_clear(&v);
  return 0;
}
