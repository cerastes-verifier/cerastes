#include <cerastes.h>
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

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

struct node *push(struct node *head)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(r, nodes(r))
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
    CERASTES_ENSURES(r, nodes(head))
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
    CERASTES_ENSURES(r, nodes(head))
    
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
    CERASTES_ENSURES(nodes(head))
{
  if (head == NULL) {
    return;
  }
  CERASTES_UNFOLD(nodes(head));
  head->cb = 0;
  CERASTES_FOLD(nodes(head));
}

void set_second(struct node *head)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(nodes(head))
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
    CERASTES_ENSURES(r, nodes(r))
{
  struct node *a = (struct node *)malloc(sizeof(struct node));
  struct node *b = (struct node *)malloc(sizeof(struct node));
  if (a == NULL || b == NULL) {
    abort();
  }
  a->next = NULL;
  a->cb = 1;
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
  CERASTES_UNFOLD(nodes(head));
  if (head == NULL) {
    return;
  }
  struct node *next = head->next;
  free(head);
  dispose(next);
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
