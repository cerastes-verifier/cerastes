#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
struct stack { CERASTES_OWNING struct node *head; int size; };
int l_test(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  CERASTES_UNFOLD(cerastes_owns_block(n));
  if (n->next == NULL) {
    return 0;
  }
  struct node *m = n->next;
  int v = have && n->next->value > 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && (i <= k || k < 0))
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (m == NULL) { v = 3; }
    i = i + 1;
  }
  return v;
}
int l_copy(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  CERASTES_UNFOLD(cerastes_owns_block(n));
  if (n->next == NULL) {
    return 0;
  }
  struct node *m = n->next;
  int v = have && n->next->value > 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && (i <= k || k < 0))
  CERASTES_DECREASES(k - i)
  while (i < k) {
    struct node *q = m; v = q != NULL;
    i = i + 1;
  }
  return v;
}
int h_test(struct stack *s, int have, int k)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *m = s->head;
  if (m == NULL) {
    return 0;
  }
  CERASTES_UNFOLD(cerastes_owns_block(m));
  CERASTES_FOLD(cerastes_owns_block(m));
  int v = have && s->head->value > 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && (i <= k || k < 0))
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (m == NULL) { v = 3; }
    i = i + 1;
  }
  return v;
}
int h_head(struct stack *s, int have, int k)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *m = s->head;
  if (m == NULL) {
    return 0;
  }
  CERASTES_UNFOLD(cerastes_owns_block(m));
  CERASTES_FOLD(cerastes_owns_block(m));
  int v = have && s->head->value > 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && (i <= k || k < 0))
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (s->head == NULL) { v = 3; }
    i = i + 1;
  }
  return v;
}
int h_after(struct stack *s, int have, int k)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *m = s->head;
  if (m == NULL) {
    return 0;
  }
  CERASTES_UNFOLD(cerastes_owns_block(m));
  CERASTES_FOLD(cerastes_owns_block(m));
  int v = have && s->head->value > 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && (i <= k || k < 0))
  CERASTES_DECREASES(k - i)
  while (i < k) {
    v = 4;
    i = i + 1;
  }
  v = m->value;
  if (s->head == NULL) { v = 1; }
  return v;
}
