// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 10 (replaces F3's retired tests/memory/negative/pred_loop_pair_two_nulls.c, a pinned false alarm of record 0070 item 10's strict row): two empty lists in one loop invariant, `nodes(a) && nodes(b)` with both null; the pair row is `a != b || a == null` and the later instance's held row counts the earlier one when they are equal (`perm(nodes(b)) >= 2 * write` then), at the entry and at the back edge, no fold inserted; the same program as the retired test, now verified; S60 (c)'s `s60_c_reverse.vpr` is its Viper
// Pre-registered from record 0074 (Part B), before any run: verifies in both modes (the retired test's program, expect `error permission @ L60`, flipped by F3: two units of `nodes(NULL)`, both held, both leak-checked and unfolded after the loop; twins: negative/pred_seq_pair_equal_not_null.c, pred_seq_pair_one_instance.c, pred_seq_pair_check_in_loop.c, pred_seq_pair_check_after_loop.c)
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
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

struct node *nodes_nil(void)
    CERASTES_ENSURES(r, nodes(r) && r == NULL)
{
  CERASTES_FOLD(nodes(NULL));
  return NULL;
}

struct node *nodes_cons(struct node *rest, int value)
    CERASTES_REQUIRES(nodes(rest) && nodes_count(rest) < INT_MAX)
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

void spin_nulls(int k)
    CERASTES_REQUIRES(0 <= k)
{
  struct node *a = nodes_nil();
  struct node *b = nodes_nil();
  if (a != NULL || b != NULL) {
    abort();
  }
  int i = 0;
  CERASTES_INVARIANT(nodes(a) && nodes(b) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    i++;
  }
  CERASTES_UNFOLD(nodes(a));
  CERASTES_UNFOLD(nodes(b));
}
