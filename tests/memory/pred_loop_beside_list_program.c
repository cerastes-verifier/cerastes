// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 'Inside the row' (check.cpp refused a predicate loop in a program that declares a list predicate until Part C lands its back edge): a user's predicate loop (`items`) and a list loop (`nodes_dispose`) in one program: both are predicate loops, each carries its own holders, neither meets the other's units
// Pre-registered from record 0071 'Inside the row' and item 8 'Loops', before any run; verifies in both modes once Part C lands (the refusal at check.cpp:7962 lifted)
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
  CERASTES_INVARIANT(items(n) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (n == NULL) {
      i++;
    } else {
      i++;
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

