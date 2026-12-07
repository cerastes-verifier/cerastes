// expect: error postcondition @ L22
// mode: c23, c++20
// twin: tests/memory/own_list_node_reader.c
// Pins: 0071 item 4: `node_value` claims a sign for the value it reads from the node
// Pre-registered from record 0071 item 4, before any run; one error: `postcondition` at the `return`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int node_value(struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(n))
    CERASTES_ENSURES(r, cerastes_owns_block(n) && r == n->value && r >= 0)
{
  return n->value;  // <- here
}
