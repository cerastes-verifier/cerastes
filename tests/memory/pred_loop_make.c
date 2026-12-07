// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0070 items 6 and 10 (a `fold` inside a loop whose invariant holds an instance, the `fold`'s value-clause row inside the loop): `nodes_make` conses `k` nodes onto `head`; `nodes(head) && nodes_count(head) == i` is the invariant (the getter after its instance), `head` a local that the loop assigns (a holder), the `fold nodes(n)` proves `nodes_count(head) < INT_MAX` from `nodes_count(head) == i` and `i < k`
// Pre-registered from record 0070 item 10, before any run; verifies in both modes: nothing leaks (the new node's token goes into `nodes(n)`; `head = n` hands the instance to the invariant's variable), the result has count `k`; `main` frees it with a loop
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

struct node *nodes_make(int k)
    CERASTES_REQUIRES(0 <= k)
    CERASTES_ENSURES(r, nodes(r) && nodes_count(r) == k)
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(NULL));
  int i = 0;
  CERASTES_INVARIANT(nodes(head) && nodes_count(head) == i && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    struct node *n = (struct node *)malloc(sizeof(struct node));
    if (n == NULL) {
      abort();
    }
    n->next = head;
    n->value = i;
    CERASTES_FOLD(nodes(n));
    head = n;
    i++;
  }
  return head;
}

void nodes_free_all(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  CERASTES_INVARIANT(nodes(n))
  CERASTES_DECREASES(nodes_count(n))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    struct node *next = n->next;
    free(n);
    n = next;
  }
  CERASTES_UNFOLD(nodes(n));
}

int main(void)
{
  struct node *l = nodes_make(3);
  nodes_free_all(l);
  return 0;
}
