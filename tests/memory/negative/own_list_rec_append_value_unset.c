// expect: error uninitialized @ L24
// mode: c23, c++20
// twin: tests/memory/own_list_rec_append.c
// Pins: 0073 items 5 and 8 for a list node: the new last node of `nodes_append` never gets `value` written: the fold on demand over the returned node has the block's flag row: one `uninitialized` at that return (the first draft left `next` unset and got three errors at the return: two `permission` of the held row of the list and an `uninitialized`; this twin leaves `value` unset, one cause one error)
// Pre-registered from record 0073 items 5 and 8, before any run; one error (UNSURE: category and line as own_list_create_next_unset.c; the recursive arm still verifies)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct node *nodes_append(struct node *n, int value)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  if (n == NULL) {
    struct node *m = (struct node *)malloc(sizeof(struct node));
    if (m == NULL) {
      abort();
    }
    m->next = NULL;
    return m;  // <- here
  }
  n->next = nodes_append(n->next, value);
  return n;
}
