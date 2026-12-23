// expect: rejected incompatible_param @ L68
// expect: rejected incompatible_param @ L74
// expect: rejected incompatible_param @ L84
// expect: rejected incompatible_param @ L91
// expect: rejected incompatible_param @ L95
// mode: c23, c++20
// twin: tests/memory/pred_place_keep.c
// Pins: item 13: another pointee type is the front end's error 167 under `cerastes verify` (a warning in C without it): an instance, a getter, a passed-on parameter, a member's address, a `const` pointee
// Written after Part N1's code (test-mutator-e); the tag is the front end's (a probe), record 0076 item 13
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

struct holder {
  struct node *head;
  int tag;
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

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes_count(n))
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    struct node *next = n->next;
    free(n);
    nodes_dispose(next);
  }
}

struct other {
  int value;
};

struct wrap {
  struct other *other;
  struct node *head;
};

void keep(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n))
{
  (void)n;
}

void in_contract(struct other **q)
    CERASTES_REQUIRES(cerastes_owns(*q) && nodes(*q))  // <- here
{
  (void)q;
}

void in_getter(struct node **n, struct other **q)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes_count(*q) > 0)  // <- here
{
  (void)n;
  (void)q;
}

void passed_on(struct other **q)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(cerastes_owns(*q))
{
  keep(q);  // <- here
}

void passed_member(struct wrap *v)
    CERASTES_REQUIRES(cerastes_owns(v->other))
    CERASTES_ENSURES(cerastes_owns(v->other))
{
  keep(&v->other);  // <- here
}

void of_const(const struct node **q)
    CERASTES_REQUIRES(cerastes_owns(*q) && nodes(*q))  // <- here
{
  (void)q;
}
