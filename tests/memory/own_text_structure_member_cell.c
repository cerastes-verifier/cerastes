// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 1718 (record 0076, "Amended by S18", item 27): a header's structure with a plain pointer member to a structure of this file, the member owned as a cell
#include <stddef.h>
#include "headers/own_text_structure_member_cell.h"

struct widget {
  int n;
};

void node_clear(struct node *n)
{
  n->payload = NULL;
}

int main(void)
{
  struct widget w = {0};
  struct node v = {&w};
  node_clear(&v);
  return 0;
}
