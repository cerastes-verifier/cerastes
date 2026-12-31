#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; int id; };
int a_loop_first_link(const struct stack *s0, struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(cerastes_owns_block(s))
{
  int i = 0; int v = 0;
  if (s->head == NULL) { return 0; }
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { v = s->head->value; i = i + 1; }
  return v;
}
int b_cond(struct node *n, struct node *m, int c) CERASTES_REQUIRES(cerastes_owns_block(n) && cerastes_owns_block(m)) CERASTES_ENSURES(cerastes_owns_block(n) && cerastes_owns_block(m))
{ return (c ? n : m)->value; }
int c_assigned_in_cond(struct node *n) CERASTES_REQUIRES(cerastes_owns_block(n)) CERASTES_ENSURES(cerastes_owns_block(n))
{ struct node *m; if ((m = n->next) != NULL && m->value > 0) { return 1; } return 0; }
void nodes_check(struct node *n) CERASTES_REQUIRES(cerastes_owns_block(n)) CERASTES_ENSURES(cerastes_owns_block(n)) { n->value = 1; }
int d_after_call(struct node *n) CERASTES_REQUIRES(cerastes_owns_block(n)) CERASTES_ENSURES(cerastes_owns_block(n))
{ struct node *m = n->next; if (m == NULL) { return 0; } m->value = 1; nodes_check(n); return m->value; }
int e_ensures_value(struct node *n) CERASTES_REQUIRES(cerastes_owns_block(n)) CERASTES_ENSURES(r, cerastes_owns_block(n) && r == n->value)
{ return n->value; }
int e2_ensures_below(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(r, (n == NULL || cerastes_owns_block(n)) && (n == NULL || r == n->value))
{ return n == NULL ? 0 : n->value; }
void f_write_after_move(struct node *h) CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h)) CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  struct node *p = h;
  CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
  while (p != NULL) { p = p->next; if (p != NULL) { p->value = 1; } }
}
int g_second_pointer(struct node *h) CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h)) CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  struct node *p = h; int last = 0;
  CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
  while (p != NULL) { last = p->value; p = p->next; }
  return last;
}
int h_return_in_loop(const int *p, const int *q, int n) CERASTES_REQUIRES(0 <= n && n <= 5 && cerastes_reads(*p) && cerastes_reads(*q))
{
  p = q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) { if (i == 2) { return *p; } i = i + 1; }
  return 0;
}
