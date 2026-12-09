// expect: error lifetime @ L48
// expect: error leak @ L57
// mode: c23, c++20
// twin: tests/memory/own_list_loop_nested_loads_head.c
// Pins: record 0073 item 13 (as amended in M4.5f5 session 3) and decision 0045's dated note: a nested ordinary loop gets the liveness-only place only when the enclosing loops carry the same place; here the head is freed BEFORE the loops (`free(h)` after `h = s->head`), so no place of the head's block exists at the loops' entries and the load of `s->head` in the INNER loop reports `lifetime` (the one test that pins `lifetime` at a nested inner load, since the retired pin own_list_loop_ordinary_nested_loads_head.c went); the second row, `leak` at the closing brace, is the same program's contract: the `ensures` does not hand `s` back, so its block site is still owned at the return (the auditor's shape, kept as run)
// Pre-registered from Audit I3 (issue 1; the auditor's probe s4_freed_before.c, `lifetime` at the inner load and `leak` at the end on the item-3 build), before any run in the suite; two errors, one per line (UNSURE: whether the outer loop's own entry reports a lifetime too: the audit's run gave the inner load only)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void consume(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

int f(struct stack *s, int k)
    CERASTES_REQUIRES(cerastes_owns_block(s) && 0 <= k && k <= 100)
    CERASTES_ENSURES(r, 0 <= r && r <= k)
{
  struct node *h = s->head;
  if (h != NULL) {
    struct node *n = h->next;
    free(h);
    consume(n);
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 2 && 0 <= i && i < k)
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      if (s->head == NULL) {  // <- here
        j++;
      } else {
        j++;
      }
    }
    i++;
  }
  return i;
}  // <- here
