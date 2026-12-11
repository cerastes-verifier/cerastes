// expect: rejected cerastes-unsupported_annotation @ L80
// mode: c23, c++20
// twin: tests/memory/pred_seq_getter_list.c
// Pins: 0074 item 3 / 0070 item 8 (home: Part G of M4.5f3, record 0074 item 17, which lifts a getter application in a check): a getter applied in a `check` is refused (a getter is applied in a contract, in a loop invariant after an instance of its predicate and as a measure alone), also when it stands in a sequence expression; found by the first run's front-end pass of the first drafts, whose content checks of `main` became helper calls (test-mutator report 4); once, at the `check` line
// Pre-registered from the first drafts' refusal (test-mutator report 4), before any run on a verifier: one rejection: `unsupported_annotation` at the `CERASTES_CHECK` line
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

struct stack {
  struct node *head;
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

void check_content_1(struct node *c)
    CERASTES_REQUIRES(nodes(c) && node_values(c) == cerastes_seq_of(int, 20, 10))
    CERASTES_ENSURES(nodes(c) && node_values(c) == cerastes_old_value(node_values(c)))
{
  (void)c;
}

int main(void)
{
  struct node *a = nodes_nil();
  struct node *b = nodes_cons(a, 10);
  struct node *c = nodes_cons(b, 20);
  CERASTES_CHECK(node_values(c) == cerastes_seq_of(int, 20, 10));  // <- here
  nodes_dispose(c);
  return 0;
}
