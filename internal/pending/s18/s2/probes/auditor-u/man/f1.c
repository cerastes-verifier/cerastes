#include <cerastes.h>
#include <stdlib.h>
struct rec { int k; };
struct node {
  CERASTES_OWNING struct node *next;
  CERASTES_OWNING struct rec *data;
  int value;
};
int first(const int *a)
    CERASTES_REQUIRES(cerastes_reads(*a))
    CERASTES_ENSURES(r, r == *a)
{
  return *a;
}
int member_array(struct node *n, int have, int i)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL && 0 <= i && i < 4)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  v = n->next->value;
  return v;
}
int payload(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  if (n->next->data != NULL) {
    v = n->next->data->k;
  }
  return v;
}
int array_only_after(struct node *n, int have, int i)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL && 0 <= i && i < 4)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  n->next->value = 3;
  return v;
}
