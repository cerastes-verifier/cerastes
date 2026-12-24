// expect: error permission @ L81
// mode: c23, c++20
// twin: tests/memory/own_deep_cap_eight.c
// Pins: 0073 item 17, LISTED LIMIT: nine open nodes: the depth is capped at eight, so the last node is not folded: the held row of the eighth level (a written `CERASTES_FOLD` for the node at the far end mends it)
// Pre-registered from record 0073 item 17 (S13), before any run; 1 error(s): `permission` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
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
  struct node *a1 = (struct node *)malloc(sizeof(struct node));
  if (a1 == NULL) {
    abort();
  }
  a1->next = NULL;
  a1->value = 1;
  struct node *a2 = (struct node *)malloc(sizeof(struct node));
  if (a2 == NULL) {
    abort();
  }
  a2->next = a1;
  a2->value = 2;
  struct node *a3 = (struct node *)malloc(sizeof(struct node));
  if (a3 == NULL) {
    abort();
  }
  a3->next = a2;
  a3->value = 3;
  struct node *a4 = (struct node *)malloc(sizeof(struct node));
  if (a4 == NULL) {
    abort();
  }
  a4->next = a3;
  a4->value = 4;
  struct node *a5 = (struct node *)malloc(sizeof(struct node));
  if (a5 == NULL) {
    abort();
  }
  a5->next = a4;
  a5->value = 5;
  struct node *a6 = (struct node *)malloc(sizeof(struct node));
  if (a6 == NULL) {
    abort();
  }
  a6->next = a5;
  a6->value = 6;
  struct node *a7 = (struct node *)malloc(sizeof(struct node));
  if (a7 == NULL) {
    abort();
  }
  a7->next = a6;
  a7->value = 7;
  struct node *a8 = (struct node *)malloc(sizeof(struct node));
  if (a8 == NULL) {
    abort();
  }
  a8->next = a7;
  a8->value = 8;
  struct node *a9 = (struct node *)malloc(sizeof(struct node));
  if (a9 == NULL) {
    abort();
  }
  a9->next = a8;
  a9->value = 9;
  nodes_dispose(a9);  // <- here
  return 0;
}
