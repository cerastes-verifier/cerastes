// expect: error leak @ L39
// mode: c23, c++20
// twin: tests/memory/own_list_loop_dispose_upto.c
// Pins: 0071 item 12 (the list row at a back edge: `forperm x: Ref [P(x)] :: x == null || x == n`): the body frees the node and stores NULL instead of the rest, so the list the inserted `unfold` made held (`n->next`'s) is held at the back edge and is not the loop's instance: `leak` at the body's closing brace (the measure is an integer, so the NULL does not add a `termination`)
// Pre-registered from record 0071 item 12, before any run; one error: `leak` at the body's closing brace (UNSURE: that the entry/exit rows and `nodes_dispose(n)` add nothing)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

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

void nodes_dispose_upto(struct node *n, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && 0 <= k && k <= 10)
{
  int i = 0;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (n != NULL && i < k) {
    free(n);
    n = NULL;
    i++;
  }  // <- here
  nodes_dispose(n);
}
