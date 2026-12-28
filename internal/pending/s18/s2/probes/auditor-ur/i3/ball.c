#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
int two(const struct node *a, const struct node *b)
    CERASTES_REQUIRES(cerastes_live(a) && cerastes_live(b))
    CERASTES_REQUIRES(a != b)
{
  return 1;
}
int isnull(const struct node *a)
    CERASTES_REQUIRES(cerastes_live(a))
{
  return a == NULL;
}
int rd(const int *a)
    CERASTES_REQUIRES(cerastes_reads(*a))
{
  return *a;
}
int inv_ne(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  CERASTES_UNFOLD(cerastes_owns_block(n));
  if (n->next == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  struct node *m = n->next;
  int i = 0;
  CERASTES_INVARIANT(m != n)
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { i = i + 1; }
  return v;
}
int live(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  CERASTES_UNFOLD(cerastes_owns_block(n));
  if (n->next == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  v = isnull(n->next);
  return v;
}
struct node *post_ne(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, (n == NULL || cerastes_owns_block(n)) && r != n)
{
  CERASTES_UNFOLD(cerastes_owns_block(n));
  if (n->next == NULL) {
    return NULL;
  }
  int v = have && n->next->value > 0;
  
  return n->next;
}
int pre_ne(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  CERASTES_UNFOLD(cerastes_owns_block(n));
  if (n->next == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  v = two(n->next, n);
  return v;
}
int ptr_member(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  CERASTES_UNFOLD(cerastes_owns_block(n));
  if (n->next == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  int *q = &n->next->value; v = rd(q);
  return v;
}
int relink(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  CERASTES_UNFOLD(cerastes_owns_block(n));
  if (n->next == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  struct node *m = n->next;
  n->next = m->next;
  free(m);
  return v;
}
