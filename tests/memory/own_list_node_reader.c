// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 items 4, 7, 8 and 12: a node-rooted reader: `cerastes_owns_block(n)` over a list node is item 4's site (the node and the list its `next` owns); a call over a fresh node whose `next` is null (the null instance made at the call) and over a node whose `next` is the stack's list (the held list, the second disjunct of the value rule, the separation row)
// Pre-registered from record 0071 items 4, 7, 8 and 12, before any run; verifies in both modes: `node_value` reads `n->value` in its body without an `unfold` (the site gives the node's cells), and `free(n)` after the call finds the block whole First-run correction (question 160, the orchestrator's decision): `node_value`'s `ensures` gains the frame `n->next == cerastes_old(n->next)` (without it the pointer below the node is arbitrary after the call and `free(n)` leaks the list: hand run, `leak` at the return); `stack_probe` is rewritten (the first draft stored the stack's own list into the node, a move, and freed the node: a leak): a node whose `next` is a fresh node (a held list, the second disjunct of the value rule at the store `n->next = m`, the separation row at the call) is read by the call and then handed to the stack.
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int node_value(struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(n))
    CERASTES_ENSURES(r, cerastes_owns_block(n) && r == n->value && n->next == cerastes_old(n->next))
{
  return n->value;
}

int node_demo(int value)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = NULL;
  n->value = value;
  int v = node_value(n);
  free(n);
  return v;
}

void stack_probe(struct stack *s, int value)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head == NULL)
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  m->next = NULL;
  m->value = 0;
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = m;
  n->value = value;
  node_value(n);
  s->head = n;
}
