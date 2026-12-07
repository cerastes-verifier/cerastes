// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 8 (the null fold on demand serves each hand-over by itself; Audit A round 4, the null-fold fix): `create_stack()` and a node whose `next` is a one-node tail, then `push_node(s, n)`: the stack's empty list and the node's tail list are two hand-overs at one call, each with its own null instance; verifies on the build with the guard as built and failed under the first guard (`perm(PL(null)) < write`)
// Pre-registered from auditor-report-A-4.md (probe /tmp/claude-1000/a4/p/new/Apos.c) before any run of this file: verifies in both modes, native-ok; the exact twin is negative/own_list_call_requires_next_null.c (the same program with a callee that requires `n->next == NULL`)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

struct stack *create_stack(void)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->head == NULL)
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) {
    abort();
  }
  s->head = NULL;
  return s;
}

void push_node(struct stack *s, struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head == NULL && cerastes_owns_block(n) && n->next != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  s->head = n;
}

struct stack *build(void)
    CERASTES_ENSURES(r, cerastes_owns_block(r))
{
  struct stack *s = create_stack();
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  m->next = NULL;
  m->value = 1;
  n->next = m;
  n->value = 0;
  push_node(s, n);
  return s;
}
