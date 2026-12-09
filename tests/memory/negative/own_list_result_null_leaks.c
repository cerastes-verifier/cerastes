// expect: error leak @ L24
// mode: c23, c++20
// twin: tests/memory/own_list_result_null.c
// Pins: 0073 items 5 and 12 for a list node: the function allocates a node and returns NULL: the node's block is held at the end and the returned value (null) is the only exemption: one `leak` at the closing brace
// Pre-registered from record 0073 items 5 and 12, before any run; one error
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct node *no_list(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  m->next = NULL;
  m->value = 0;
  return NULL;
}  // <- here
