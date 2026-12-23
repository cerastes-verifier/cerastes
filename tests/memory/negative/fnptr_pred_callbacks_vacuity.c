// expect: error check @ L60
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_callbacks.c
// Pins: record 0076 item 9 (D3): `unfold` gives the clauses and nothing about the rest of the list: the state after it is not contradictory
// Pre-registered from record 0076 item 9 before the run of M4.7 session 4; checked against it
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int (*cb)(int);
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE int count(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + count(n->next));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && count(n->next) < INT_MAX && n->cb != NULL);
}

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

struct node *push(struct node *head)
    CERASTES_REQUIRES(nodes(head) && count(head) < INT_MAX)
    CERASTES_ENSURES(r, nodes(r) && count(r) == cerastes_old_value(count(head)) + 1)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = head;
  n->cb = inc;
  CERASTES_FOLD(nodes(n));
  return n;
}

int run_all(struct node *head, int x)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(r, nodes(head) && count(head) == cerastes_old_value(count(head)))
    CERASTES_DECREASES(count(head))
{
  if (head == NULL) {
    return x;
  }
  CERASTES_UNFOLD(nodes(head));
  int y = head->cb(x);
  CERASTES_CHECK(head->next != NULL);  // <- here
  struct node *next = head->next;
  int r = run_all(next, y);
  CERASTES_FOLD(nodes(head));
  return r;
}

void dispose(struct node *head)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_DECREASES(count(head))
{
  CERASTES_UNFOLD(nodes(head));
  if (head != NULL) {
    struct node *next = head->next;
    free(head);
    dispose(next);
  }
}

int main(void)
{
  CERASTES_FOLD(nodes(NULL));
  struct node *a = push(NULL);
  struct node *b = push(a);
  int r = run_all(b, 0);
  dispose(b);
  return r > 0 ? 0 : 1;
}
