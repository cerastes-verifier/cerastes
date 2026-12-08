#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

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
  b->next = a;
  b->value = 2;
  CERASTES_FOLD(cerastes_owns_block(a));
  nodes_dispose(b);
  nodes_dispose(a);
  return 0;
}
