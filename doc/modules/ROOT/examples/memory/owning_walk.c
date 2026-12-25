// expect: verified
// expect: native-ok
// mode: c23, c++20
// Loops that walk a list and keep it: a count, a search and an append leave the nodes where they are, and the function holds the whole list again afterwards.
// Derived from tests/memory/own_walk_append.c.
// tag::source[]
#include <cerastes.h>
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int list_length(struct node *head)
    CERASTES_REQUIRES(head == NULL || cerastes_owns_block(head))
    CERASTES_ENSURES(r, (head == NULL || cerastes_owns_block(head)) && 0 <= r)
{
  struct node *n = head;
  int k = 0;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && 0 <= k)
  while (n != NULL) {
    if (k < INT_MAX) {
      k++;
    }
    n = n->next;
  }
  return k;
}

bool list_contains(struct node *head, int value)
    CERASTES_REQUIRES(head == NULL || cerastes_owns_block(head))
    CERASTES_ENSURES(r, head == NULL || cerastes_owns_block(head))
{
  struct node *n = head;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    if (n->value == value) {
      return true;
    }
    n = n->next;
  }
  return false;
}

struct node *list_append(struct node *head, struct node *tail)
    CERASTES_REQUIRES((head == NULL || cerastes_owns_block(head)) && (tail == NULL || cerastes_owns_block(tail)))
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  if (head == NULL) {
    return tail;
  }
  struct node *n = head;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && n != NULL)
  while (n->next != NULL) {
    n = n->next;
  }
  n->next = tail;
  return head;
}

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

int main(void)
{
  struct node *a = (struct node *)malloc(sizeof(struct node));
  if (a == NULL) {
    abort();
  }
  a->next = NULL;
  a->value = 1;
  struct node *b = (struct node *)malloc(sizeof(struct node));
  if (b == NULL) {
    abort();
  }
  b->next = NULL;
  b->value = 2;
  a = list_append(a, b);
  list_length(a);
  list_contains(a, 2);
  nodes_dispose(a);
  return 0;
}
// end::source[]
