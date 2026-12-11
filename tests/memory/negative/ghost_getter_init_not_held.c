// expect: error permission @ L68
// expect: native-ok
// mode: c23, c++20
// twin: tests/memory/ghost_getter_init.c
// Pins: 0074 item 17: a getter application in a ghost initializer over an instance NOT held at that point (`p` has no contract): the held row fails at the statement's line
// Pre-registered from record 0074 (Part G), before any run: one error at the initializer's line, category `permission` (the held row of a getter application, as pred_get_framing_*'s `permission`; UNSURE: it may be `precondition`), in both modes; the first run may correct an expect line by hand (question 160) with the reason written in this header | CORRECTED after the first run on g1 (question 160): the test's own `(void)p;` at L67 drew an unrelated `lifetime` error (a use of a pointer parameter with no contract); the line is replaced by a comment and the parameter marked `[[maybe_unused]]` (the native build has -Wunused-parameter) so every line number stays; the expectation (permission at L68) is unchanged
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE cerastes_seq(int) node_values(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? cerastes_seq_empty(int) : cerastes_seq_concat(cerastes_seq_of(int, n->value), node_values(n->next)));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

struct node *nodes_nil(void)
    CERASTES_ENSURES(r, nodes(r) && r == NULL && node_values(r) == cerastes_seq_empty(int))
{
  CERASTES_FOLD(nodes(NULL));
  return NULL;
}

struct node *nodes_cons(struct node *rest, int value)
    CERASTES_REQUIRES(nodes(rest))
    CERASTES_ENSURES(r, nodes(r) && r != NULL && node_values(r) == cerastes_seq_concat(cerastes_seq_of(int, value), cerastes_old_value(node_values(rest))))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = rest;
  n->value = value;
  CERASTES_FOLD(nodes(n));
  return n;
}

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  CERASTES_INVARIANT(nodes(n))
  CERASTES_DECREASES(cerastes_seq_len(node_values(n)))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    struct node *next = n->next;
    free(n);
    n = next;
  }
  CERASTES_UNFOLD(nodes(n));
}

void peek_unheld([[maybe_unused]] struct node *p)
{
  // p is named only in the ghost code below: a `(void)p;` is a real use of a parameter that may dangle (a `lifetime` error)
  CERASTES_GHOST(cerastes_seq(int) v = node_values(p));  // <- here
}
