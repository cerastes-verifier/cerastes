// expect: verified
// expect: native-ok
// mode: c23, c++20
// The mended form of owning_walk_lent_error.c: the answer of the search is kept in a local, so the list is given back before the `if`.
#include <cerastes.h>
#include <stdbool.h>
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
  bool found = p != NULL;
  if (!found) {
    head = list_push(head, value);
  }
  return head;
}
// end::insert[]
