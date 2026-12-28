#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int plain_bodies(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  if (k)
    v = have && n->next != NULL && n->next->value > 0;
  else if (have && n->next != NULL && n->next->value > 1)
    v = 2;
  else
    v = have && n->next != NULL && n->next->value > 2;
  if (k > 2)
    switch (have ? (n->next != NULL ? n->next->value : 0) : 0) {
    default:
      v = 3;
    }
  if (k > 3)
    return have && n->next != NULL && n->next->value > 2;
  do
    v = have && n->next != NULL && n->next->value > 2;
  while (0);
  return v;
}
