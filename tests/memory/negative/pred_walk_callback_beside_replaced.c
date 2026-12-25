// expect: error postcondition @ L73
// mode: c23, c++20
// twin: tests/memory/pred_walk_callback_beside.c
// Pins: 0077 items 2 to 7 and 0076 item 24: the holder's callback is replaced behind the walk and the `ensures` says it is unchanged
// Written from Audit F's program p/cb6w.c (S14 session 2), which ran on the frozen snapshot f1 before this file's first run; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int fn_t(int);

struct node {
  struct node *next;
  fn_t *cb;
};

struct holder {
  fn_t *cb;
  int uses;
};

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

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
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && n->cb != NULL && nodes_count(n->next) < INT_MAX);
}

CERASTES_PREDICATE bool armed(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb != NULL;
}

CERASTES_PURE fn_t *armed_cb(struct holder *h)
    CERASTES_REQUIRES(armed(h))
{
  return cerastes_unfolding(armed(h), h->cb);
}

int run(struct node *head, struct holder *h, int x)
    CERASTES_REQUIRES(nodes(head) && armed(h))
    CERASTES_ENSURES(r, nodes(head) && armed(h) && armed_cb(h) == cerastes_old_value(armed_cb(h)) && nodes_count(head) == cerastes_old_value(nodes_count(head)))
{
  struct node *n = head;
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n) && i + nodes_count(n) == cerastes_old_value(nodes_count(head)))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS(nodes_count(n) <= INT_MAX - i, cerastes_whole(nodes_count(n)) == i + nodes_count(n))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    x = n->cb(x);
    n = n->next;
    i++;
  }
  (void)i;
  CERASTES_UNFOLD(armed(h));
  h->cb = inc;
  CERASTES_FOLD(armed(h));
  return x;
}
