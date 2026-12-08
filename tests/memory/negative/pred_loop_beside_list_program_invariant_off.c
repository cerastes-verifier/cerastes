// expect: error invariant-preserved @ L37
// mode: c23, c++20
// twin: tests/memory/pred_loop_beside_list_program.c
// Pins: 0071 'Inside the row' and 0070 item 10: the same user's predicate loop with a step of 2: `i <= k` is not preserved: one `invariant-preserved` at the invariant clause (the loop's own rows, in a program with a list predicate, still hold)
// Pre-registered from record 0071 item 8, before any run; one error: `invariant-preserved` at the invariant line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

struct item {
  struct item *next;
  int x;
};

CERASTES_PREDICATE bool items(struct item *n);

CERASTES_PREDICATE bool items(struct item *n)
{
  return n == NULL || (cerastes_owns_block(n) && items(n->next));
}

int count_items(int k)
    CERASTES_REQUIRES(0 <= k && k <= 100)
    CERASTES_ENSURES(r, r == k)
{
  struct item *n = NULL;
  CERASTES_FOLD(items(NULL));
  int i = 0;
  CERASTES_INVARIANT(items(n) && 0 <= i && i <= k)  // <- here
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (n == NULL) {
      i += 2;
    } else {
      i += 2;
    }
  }
  CERASTES_UNFOLD(items(n));
  return i;
}

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

