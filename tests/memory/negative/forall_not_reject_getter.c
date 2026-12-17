// expect: rejected cerastes-unsupported_annotation @ L23
// mode: c23, c++20
// twin: tests/memory/forall_not_eq_char.c
// Pins: 0075 item 14 (question 597, audit Q S5): the lift accepts a `cerastes_forall` under `!` only in the whole `ensures` clause of a read `pure` function that is no getter (a `pure` function whose contract holds a predicate instance is a getter); here a getter's `ensures` is `r || !forall(..)`: the position refusal (`unsupported_annotation`, the quantifier's line). The `expect:` grammar compares the category and the line only, so this pin cannot tell the exclusion from the getter rule's own refusal of the same clause (both are `unsupported_annotation`; the positive form `!r || forall(..)` is refused by the getter rule too): the position text is compared by `rejections.py`'s record of every rejection's text
// Pre-registered from the audit Q report (S5) and record 0075 item 14 (the 597 lift), before the first run; question 160 applies to the expect line
#include <cerastes.h>
#include <stddef.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE bool pos_at(int k, const int *a, int n)
{
  return !(0 <= k && k < n) || a[k] > 0;
}

CERASTES_PURE bool g(struct node *n, const int *a, int m)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, r || !cerastes_forall(pos_at, a, m))  // <- here
{
  return true;
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

void use(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(nodes(n))
{
  (void)n;
}
