#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
struct tree {
  CERASTES_OWNING struct tree *l;
  CERASTES_OWNING struct tree *r;
  int value;
};
struct box {
  CERASTES_OWNING struct node *head;
};
int id(int x) CERASTES_ENSURES(r, r == x) { return x; }

int uninit(struct node *n, int x)
    CERASTES_REQUIRES(n != nullptr && (n == nullptr || cerastes_owns_block(n)))
    CERASTES_ENSURES(r, n == nullptr || cerastes_owns_block(n))
{
  int have;
  bool b;
  struct node *q;
  if (x) { have = 1; b = false; q = nullptr; } else { have = 0; b = true; q = n; }
  int v = have && n->next->value > 0;
  v = b && n->next->value > 0;
  v = q != nullptr && n->next->value > 0;
  v = q == nullptr ? 0 : q->next->value;
  CERASTES_INVARIANT(n != nullptr && (n == nullptr || cerastes_owns_block(n)))
  for (int i = 0; i < 3; ++i)
  {
    int w = i > 0 && n->next->value > 0;
    v = w && i < 2 && n->next->next->value > w;
    if (w || (i != 1 && n->next->value)) v = 3;
  }
  return id(have ? n->next->value : 0);
}
int loops(struct node *n, int x, int k)
    CERASTES_REQUIRES(n != nullptr && (n == nullptr || cerastes_owns_block(n)))
    CERASTES_ENSURES(r, n == nullptr || cerastes_owns_block(n))
{
  int v = 0, i = 0;
  CERASTES_INVARIANT(0 <= i)
  CERASTES_INVARIANT(n != nullptr && (n == nullptr || cerastes_owns_block(n)))
  CERASTES_DECREASES(k - i)
  while (i < k) {
    v = x != 0 && id(x) > 1 && n->next->value > 0;
    v += x > 1 && n->next->value > 0;
    if (x > 3 && n->next->value > 1) { if (x > 4 || n->next->value > 1) continue; }
    ++i;
  }
  if (x > 3 && n->next->value > 1) return x && n->next->value;
  switch (x ? n->next->value : 2) { case 1: { return !x || n->next->value; } default: break; }
  if (x && n->next) { free(n->next); n->next = nullptr; }
  return x && n->next != nullptr && k ? n->next->value : 0;
}
int trees(struct tree *t, bool a, bool b)
    CERASTES_REQUIRES(t != nullptr && (t == nullptr || cerastes_owns_block(t)))
    CERASTES_ENSURES(r, t == nullptr || cerastes_owns_block(t))
{
  int v = a ? t->l->value : t->r->value;
  v = (a && t->l->r->value) || (b && t->r->l->value) || (a != b && t->l->l->value);
  v = a == b ? (a ? t->l->r->value : 1) : t->r->r->r->value;
  t->value = a && t->l->value;
  if (a) t->l->value = b ? t->l->r->value : 0;
  return v;
}
int boxes(struct box *s, struct box *m, int a)
    CERASTES_REQUIRES(s != nullptr && cerastes_owns_block(s))
    CERASTES_REQUIRES(m != nullptr && cerastes_owns_block(m))
    CERASTES_ENSURES(r, cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(m))
{
  int v = a && s->head->next->value;
  v = a > 2 ? m->head->value : s->head->value;
  CERASTES_CHECK(!a || s->head->value == s->head->value);
  return v;
}
