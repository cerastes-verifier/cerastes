// expect: rejected cerastes-unsupported_statement @ L37
// mode: c23, c++20
// twin: tests/memory/own_list_loop_ordinary_loads_head.c
// Pins: 0073 item 13 ("never in a predicate loop"): a PREDICATE loop (its invariant holds the instance over the local list `n`) that also loads the link leaf `s->head` of a `requires` block site: no liveness-only place is made in a predicate loop, and the reader refuses the loop (it uses the pointer variable `s`, which is not the argument of an instance of its invariants; home M8), at the loop keyword
// Pre-registered from record 0073 item 13, before any run; one rejection (UNSURE: the tag and line are edg-backend's reading of `predicate_loop_ok`: `unsupported_statement` at the loop keyword). Reshaped after the first run (a test-writing error, no expect line changed): the first version held an `owns_block(s)` atom beside an instance in one contract, refused at the `requires` (M8, decision 0069 item 4) besides the loop; the list is now a local of the function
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

int build_and_probe(struct stack *s, int k)
    CERASTES_REQUIRES(cerastes_owns_block(s) && 0 <= k && k <= 100)
    CERASTES_ENSURES(r, cerastes_owns_block(s) && 0 <= r && r <= k)
{
  struct node *n = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k && (n == NULL || cerastes_owns_block(n)))
  CERASTES_DECREASES(k - i)
  while (i < k) {  // <- here
    struct node *m = (struct node *)malloc(sizeof(struct node));
    if (m == NULL) {
      abort();
    }
    m->next = n;
    m->value = (s->head == NULL) ? 1 : 2;
    n = m;
    i++;
  }
  nodes_dispose(n);
  return i;
}
