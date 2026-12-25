// expect: error permission @ L37
// mode: c23, c++20
// A search, then an insert inside the `if` that still reads the walking pointer: the list is lent there.
// Derived from tests/memory/own_walk_found_then_insert.c.
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct node *list_push(struct node *head, int value)
    CERASTES_REQUIRES(head == NULL || cerastes_owns_block(head))
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = head;
  n->value = value;
  return n;
}

// tag::insert[]
struct node *list_add_missing(struct node *head, int value)
    CERASTES_REQUIRES(head == NULL || cerastes_owns_block(head))
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  struct node *p = head;
  CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
  while (p != NULL && p->value != value) {
    p = p->next;
  }
  if (p == NULL) {
    head = list_push(head, value);
  }
  return head;
}
// end::insert[]
