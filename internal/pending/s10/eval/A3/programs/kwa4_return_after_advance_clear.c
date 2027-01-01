#include <cerastes.h>
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

static void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

static struct node *cons(int v, struct node *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  struct node *a = (struct node *)malloc(sizeof(struct node));
  if (a == NULL) {
    abort();
  }
  a->next = t;
  a->value = v;
  return a;
}

void work(struct node *head, int value)
    CERASTES_REQUIRES(head == NULL || cerastes_owns_block(head))
    CERASTES_ENSURES(head == NULL || cerastes_owns_block(head))
{
  struct node *n = head;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    n->value = 0;
    if (next != NULL && next->value == value) {
      n = next;
      n->next = NULL;
      return;
    }
    n = next;
  }
}

int main(void)
{
  struct node *a = cons(3, NULL);
  a = cons(2, a);
  a = cons(1, a);
  work(a, 2);
  nodes_dispose(a);
  return 0;
}
