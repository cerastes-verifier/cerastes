// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0070 items 1, 3, 4, 6, 7 (a nullable recursive predicate `nodes`, VeriFast stack.c's list without a count): the guard, one nested instance of the predicate itself; a NULL and a non-NULL instance at each contract form (`requires` of `nodes_pass` and `nodes_cons`, `ensures` of `nodes_nil` and `nodes_cons`, a call of `nodes_pass` on a null and a non-null list, a `return` of a null and of a non-null list); `fold` of a null constant; `unfold` of a null instance (item 7: the ports unfold it)
// Pre-registered from record 0070 items 1, 3, 4, 6 and 7, before any run; verifies in both modes: `nodes_nil` folds `nodes(NULL)` and returns it (every row under `a != null ==>` is vacuous), `nodes_cons` folds a fresh node over `nodes(rest)` (rest null or not), `nodes_tail` unfolds a list that may be empty, `nodes_pass` takes and gives back an instance, `nodes_discard_nil` unfolds the null instance and so leaks nothing, `nodes_demo` calls with a null instance, a non-null one and returns a possibly null one. UNSURE: the spelling of the null `fold` (P88 (c)) and the prototype first (P88 (b)); regenerate with build/m4.5f2/s1/test-mutator/gen_part_a.py
#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

struct node *nodes_nil(void)
    CERASTES_ENSURES(r, nodes(r) && r == NULL)
{
  CERASTES_FOLD(nodes(NULL));
  return NULL;
}

struct node *nodes_cons(struct node *rest, int value)
    CERASTES_REQUIRES(nodes(rest))
    CERASTES_ENSURES(r, nodes(r) && r != NULL)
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

struct node *nodes_tail(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, nodes(r))
{
  CERASTES_UNFOLD(nodes(n));
  if (n == NULL) {
    CERASTES_FOLD(nodes(n));
    return n;
  }
  struct node *next = n->next;
  free(n);
  return next;
}

void nodes_pass(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(nodes(n))
{
  (void)n;
}

void nodes_discard_nil(void)
{
  struct node *n = nodes_nil();
  CERASTES_UNFOLD(nodes(n));
  (void)n;
}

struct node *nodes_demo(void)
    CERASTES_ENSURES(r, nodes(r))
{
  struct node *a = nodes_nil();
  nodes_pass(a);
  struct node *b = nodes_cons(a, 1);
  nodes_pass(b);
  struct node *c = nodes_cons(b, 2);
  struct node *d = nodes_tail(c);
  return d;
}
