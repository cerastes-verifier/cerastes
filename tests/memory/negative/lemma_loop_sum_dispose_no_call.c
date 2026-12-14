// expect: error invariant-entry @ L57
// expect: native-ok
// mode: c23, c++20
// twin: tests/memory/lemma_loop_sum_dispose.c
// Pins: 0074 item 18 and S60 (d) `s60_d_dispose_no_lemma_fail.vpr`: without the lemma before the loop the invariant's first fact the lemma supplied (`len(old(node_values(p))) <= INT_MAX`) does not hold on entry (one error at the invariant's line; the call in the iteration keeps the body's rows true)
// Pre-registered from record 0074 (Part L), before any run: one error, category `invariant-entry` at the marked line (the lemma call BEFORE the loop is replaced by a check (the call in the iteration stays)). UNSURE: only the pre-loop call is dropped (S60's twin dropped both and expects the one entry error); the in-loop call keeps the iteration's proof, so no `invariant-preserved` should join it. the first run may correct an expect line by hand (question 160) with the reason written in this header.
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
  CERASTES_CHECK(acc == 0);
  CERASTES_INVARIANT(nodes(n) && cerastes_seq_len(cerastes_old_value(node_values(p))) <= INT_MAX && acc + seq_sum(node_values(n)) == seq_sum(cerastes_old_value(node_values(p))))  // <- here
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
