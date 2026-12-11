// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 6, 8, 9 (S60 spike `sum_nohelp.vpr`: a loop that sums and disposes): `acc + seq_sum(node_values(n)) == seq_sum(old(node_values(head)))` as the invariant's sequence conjunct, with a stated bound on `acc` (so the `+` of the invariant has its overflow row), `requires` length < 1000 (so `seq_sum`'s bound applies: no guard to discharge); `acc += n->value` under the bound the invariant derives
// Pre-registered from record 0074 (Part B), before any run: verifies in both modes (twin: negative/pred_seq_loop_sum_dispose_acc.c). UNSURE and the riskiest of the file list: the bound of `acc` is not an obvious consequence (`acc = total - rest`, both within `INT_MAX * 1000`); a false alarm at the `acc +=` row or at the invariant is a tool or test mistake to classify at the first run (a wider constant, or a `requires` of 100) ; corrected after its first run (question 160, test-mutator report 7): the first run reported `invariant-preserved` at the invariant of the positive; the invariant did not bound the length of `node_values(n)`, so `seq_sum(node_values(n))` carried no bound (its `ensures` is guarded by `INT_MAX < len ||`) and `acc`'s bound could not be kept: the conjunct `cerastes_seq_len(node_values(n)) < 1000` is added to the invariant (same line, no line number moves; the twin carries it too so that its one error stays the accumulator)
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
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && cerastes_seq_len(node_values(n->next)) < INT_MAX);
}

struct node *nodes_nil(void)
    CERASTES_ENSURES(r, nodes(r) && r == NULL && node_values(r) == cerastes_seq_empty(int))
{
  CERASTES_FOLD(nodes(NULL));
  return NULL;
}

struct node *nodes_cons(struct node *rest, int value)
    CERASTES_REQUIRES(nodes(rest) && cerastes_seq_len(node_values(rest)) < INT_MAX)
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

CERASTES_PURE long long seq_sum(cerastes_seq(int) s)
    CERASTES_ENSURES(r, INT_MAX < cerastes_seq_len(s) || ((long long)INT_MIN * (long long)cerastes_seq_len(s) <= r && r <= (long long)INT_MAX * (long long)cerastes_seq_len(s)))
    CERASTES_DECREASES(cerastes_seq_len(s))
{
  return (cerastes_seq_len(s) == 0 || INT_MAX < cerastes_seq_len(s)) ? 0 : cerastes_seq_at(s, 0) + seq_sum(cerastes_seq_drop(s, 1));
}

long long nodes_sum_dispose(struct node *head)
    CERASTES_REQUIRES(nodes(head) && cerastes_seq_len(node_values(head)) < 1000)
    CERASTES_ENSURES(r, r == seq_sum(cerastes_old_value(node_values(head))))
{
  struct node *n = head;
  long long acc = 0;
  CERASTES_INVARIANT(nodes(n) && cerastes_seq_len(node_values(n)) < 1000 && -4294967296000LL <= acc && acc <= 4294967296000LL && acc + seq_sum(node_values(n)) == seq_sum(cerastes_old_value(node_values(head))))
  CERASTES_DECREASES(cerastes_seq_len(node_values(n)))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    struct node *next = n->next;
    acc += n->value;
    free(n);
    n = next;
  }
  CERASTES_UNFOLD(nodes(n));
  return acc;
}
