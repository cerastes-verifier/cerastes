// expect: rejected cerastes-unsupported_annotation @ L20
// mode: c23, c++20
// twin: tests/memory/own_list_loop_dispose_written.c
// Pins: 0071 item 10 and 'Not built' (home M4.5f5, recursion): a FUNCTION's `decreases` over a list (`nodes_dispose_rec`): `unsupported_annotation` at the clause (today it falls into `spec_block_atom`'s 'a permission atom in a termination measure')
// Pre-registered from record 0071 item 10, before any run; one rejection: `unsupported_annotation` at the function's `decreases` clause
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void nodes_dispose_rec(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_DECREASES(n == NULL || cerastes_owns_block(n))  // <- here
{
  if (n == NULL) {
    return;
  }
  struct node *next = n->next;
  free(n);
  nodes_dispose_rec(next);
}
