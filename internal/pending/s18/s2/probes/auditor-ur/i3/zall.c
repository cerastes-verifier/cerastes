#include <cerastes.h>
#include <stdlib.h>
#include <stdint.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
int same(const struct node *a, const struct node *b)
{
  return a == b;
}
int isnull(const struct node *a)
{
  return a == NULL;
}
int check_ne(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  CERASTES_UNFOLD(cerastes_owns_block(n));
  if (n->next == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  CERASTES_CHECK(n->next != n);
  return v;
}
int code_ne(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  CERASTES_UNFOLD(cerastes_owns_block(n));
  if (n->next == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  if (n->next == n) { v = 3; }
  return v;
}
int code_ne_value(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  CERASTES_UNFOLD(cerastes_owns_block(n));
  if (n->next == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  int d = n->next == n; CERASTES_CHECK(d == 0);
  return v;
}
int alias_check(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  CERASTES_UNFOLD(cerastes_owns_block(n));
  if (n->next == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  struct node *m = n->next; CERASTES_CHECK(m != n);
  return v;
}
int pass_plain(struct node *n, int have)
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
int pass_two(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  CERASTES_UNFOLD(cerastes_owns_block(n));
  if (n->next == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  v = same(n->next, n);
  return v;
}
int alias_null(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  CERASTES_UNFOLD(cerastes_owns_block(n));
  if (n->next == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  struct node *m = n->next; if (m != NULL) { v = 1; }
  return v;
}
int store(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  CERASTES_UNFOLD(cerastes_owns_block(n));
  if (n->next == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  struct node *t; struct node **pp = &t; *pp = n->next; v = t == NULL;
  return v;
}
int diff(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  CERASTES_UNFOLD(cerastes_owns_block(n));
  if (n->next == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  v = (int)(&n->value - &n->value);
  return v;
}
