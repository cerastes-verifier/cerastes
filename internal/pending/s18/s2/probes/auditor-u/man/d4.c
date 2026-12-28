#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
struct stack {
  CERASTES_OWNING struct node *head;
  int size;
};

int loops(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  int i = 0;
  if (k < 0) {
    return 0;
  }
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && n != NULL && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    i = i + 1;
    if (have > 7) {
      continue;
    }
    v = have && n->next != NULL && n->next->value > 0;
    switch (have ? (n->next != NULL ? n->next->value : 0) : 0) {
    case 1: {
      v = have && n->next != NULL && n->next->value > 1;
      break;
    }
    default:
      break;
    }
    if (v > 0 && n->next != NULL && n->next->value > 7) {
      have = 0;
      break;
    }
    have = have > 0 && n->next != NULL && n->next->value > 0;
  }
  return have && n->next != NULL && n->next->value > 0;
}
