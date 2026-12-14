// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 16 to 18 and 0070 item 11 (S60 (d) `s60_d_lemmas.vpr`: `nodes_unroll` and `nodes_sum_dispose`): a predicate loop (the invariant holds the instance `nodes(n)`) that consumes a list and keeps `acc + seq_sum(node_values(n)) == seq_sum(old(node_values(p)))`; a lemma over the predicate (`nodes_unroll`: unfold, a local, the recursive call, fold) called before the loop and in each iteration gives `len(values) <= INT_MAX` and the one-step unrolling of `seq_sum`; the loop holds a lemma call whose contract holds an instance
// Pre-registered from record 0074 (Part L), before any run: verifies in both modes (twins: lemma_loop_sum_dispose_no_call.c). UNSURE and the riskiest of the list: (a) the loop is a predicate loop through the lemma call (item 11) as well as through its invariant, and `free(n)` after the call and the `unfold`; (b) the invariant's conjunct `len(old(node_values(p))) <= INT_MAX` is S60's (it is needed for the `+` bound); (c) the lemma's `ensures` with `cerastes_old_value(node_values(n))` on the same instance (as `nodes_unroll` in S60); (d) the size of the lemma's `ensures` conjunction and the quantifier `sq_in` in the invariant's rows (S60 verified it in 5 s). the first run may correct an expect line by hand (question 160) with the reason written in this header.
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
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && cerastes_seq_len(node_values(n->next)) < INT_MAX);
}

CERASTES_PURE long long seq_sum(cerastes_seq(int) s)
    CERASTES_ENSURES(r, INT_MAX < cerastes_seq_len(s) || ((long long)INT_MIN * (long long)cerastes_seq_len(s) <= r && r <= (long long)INT_MAX * (long long)cerastes_seq_len(s)))
    CERASTES_DECREASES(cerastes_seq_len(s))
{
  return (cerastes_seq_len(s) == 0 || INT_MAX < cerastes_seq_len(s)) ? 0 : cerastes_seq_at(s, 0) + seq_sum(cerastes_seq_drop(s, 1));
}

CERASTES_LEMMA(void nodes_unroll(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(nodes(n) && node_values(n) == cerastes_old_value(node_values(n)) && cerastes_seq_len(node_values(n)) <= INT_MAX && (cerastes_seq_len(node_values(n)) == 0 || seq_sum(node_values(n)) == cerastes_seq_at(node_values(n), 0) + seq_sum(cerastes_seq_drop(node_values(n), 1))))
    CERASTES_DECREASES(cerastes_seq_len(node_values(n)))
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    struct node *next = n->next;
    nodes_unroll(next);
  }
  CERASTES_FOLD(nodes(n));
})

long long nodes_sum_dispose(struct node *p)
    CERASTES_REQUIRES(nodes(p))
    CERASTES_ENSURES(r, r == seq_sum(cerastes_old_value(node_values(p))))
{
  struct node *n = p;
  long long acc = 0;
  CERASTES_GHOST(nodes_unroll(n));
  CERASTES_INVARIANT(nodes(n) && cerastes_seq_len(cerastes_old_value(node_values(p))) <= INT_MAX && acc + seq_sum(node_values(n)) == seq_sum(cerastes_old_value(node_values(p))))
  CERASTES_DECREASES(cerastes_seq_len(node_values(n)))
  while (n != NULL) {
    CERASTES_GHOST(nodes_unroll(n));
    CERASTES_UNFOLD(nodes(n));
    struct node *next = n->next;
    acc += n->value;
    free(n);
    n = next;
  }
  CERASTES_UNFOLD(nodes(n));
  return acc;
}
