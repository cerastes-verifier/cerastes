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

int ifinit(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  if (int k = have; k && n->next != nullptr && n->next->value > 0) {
    v = 1;
  }
  switch (int k = have; k && n->next != nullptr && n->next->value > 0 ? 1 : 0) {
  case 1:
    v = 2;
  }
  return v;
}
