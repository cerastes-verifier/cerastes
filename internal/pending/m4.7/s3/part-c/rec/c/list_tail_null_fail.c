#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef unsigned long long fp_t;

static int inc(int x)
    CERASTES_ENSURES(r, r == (x < 100 ? x + 1 : x))
{
  return x < 100 ? x + 1 : x;
}

int fnptr_ext_k(int x, fp_t fp)
    CERASTES_REQUIRES(true);

int fnptr_call_k(int x, fp_t fp)
    CERASTES_REQUIRES(fp != 0)
{
  if (fp == 1) {
    return inc(x);
  }
  return fnptr_ext_k(x, fp);
}

struct node {
  struct node *next;
  fp_t cb;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE int nodes_count(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->next) < INT_MAX);
}

struct node *push(struct node *head)
    CERASTES_REQUIRES(nodes(head) && nodes_count(head) < INT_MAX)
    CERASTES_ENSURES(r, nodes(r) && nodes_count(r) == cerastes_old_value(nodes_count(head)) + 1)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = head;
  n->cb = 1;
  CERASTES_FOLD(nodes(n));
  return n;
}

int fire_first(struct node *head, int x)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(r, nodes(head) && nodes_count(head) == cerastes_old_value(nodes_count(head)))
{
  if (head == NULL) {
    return x;
  }
  CERASTES_UNFOLD(nodes(head));
  int r = fnptr_call_k(x, head->cb);
  CERASTES_FOLD(nodes(head));
  return r;
}

int fire_all(struct node *head, int x)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(r, nodes(head) && nodes_count(head) == cerastes_old_value(nodes_count(head)))
    CERASTES_DECREASES(nodes_count(head))
{
  if (head == NULL) {
    return x;
  }
  CERASTES_UNFOLD(nodes(head));
  int y = fnptr_call_k(x, head->cb);
  struct node *next = head->next;
  int z = fire_all(next, y);
  CERASTES_FOLD(nodes(head));
  return z;
}

void clear_first(struct node *head)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(nodes(head) && nodes_count(head) == cerastes_old_value(nodes_count(head)))
{
  if (head == NULL) {
    return;
  }
  CERASTES_UNFOLD(nodes(head));
  head->cb = 1;
  CERASTES_FOLD(nodes(head));
}

void set_second(struct node *head)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(nodes(head) && nodes_count(head) == cerastes_old_value(nodes_count(head)))
{
  if (head == NULL) {
    return;
  }
  CERASTES_UNFOLD(nodes(head));
  struct node *t = head->next;
  if (t != NULL) {
    CERASTES_UNFOLD(nodes(t));
    t->cb = 1;
    CERASTES_FOLD(nodes(t));
  }
  CERASTES_FOLD(nodes(head));
}

struct node *two(void)
    CERASTES_ENSURES(r, nodes(r) && nodes_count(r) == 2)
{
  struct node *a = (struct node *)malloc(sizeof(struct node));
  struct node *b = (struct node *)malloc(sizeof(struct node));
  if (a == NULL || b == NULL) {
    abort();
  }
  a->next = NULL;
  a->cb = 0;
  b->next = a;
  b->cb = 1;
  CERASTES_FOLD(nodes(NULL));
  CERASTES_FOLD(nodes(a));
  CERASTES_FOLD(nodes(b));
  return b;
}

void dispose(struct node *head)
    CERASTES_REQUIRES(nodes(head))
{
  CERASTES_INVARIANT(nodes(head))
  CERASTES_DECREASES(nodes_count(head))
  while (head != NULL) {
    CERASTES_UNFOLD(nodes(head));
    struct node *next = head->next;
    free(head);
    head = next;
  }
  CERASTES_UNFOLD(nodes(head));
}

int main(void)
{
  struct node *h = NULL;
  CERASTES_FOLD(nodes(h));
  h = push(h);
  h = push(h);
  int r = fire_first(h, 1);
  r = fire_all(h, r);
  clear_first(h);
  set_second(h);
  r = fire_all(h, r);
  dispose(h);
  struct node *t = two();
  r = fire_all(t, r);
  dispose(t);
  (void)r;
  return 0;
}
