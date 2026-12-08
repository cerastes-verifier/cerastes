// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 8 'Loops' (Audit CL re-read, e3): the hand-over of the first test inside an INNER loop, itself inside an outer loop: the outer loop holds the inner (a predicate loop at any depth, record 0070 item 11) and the inner holds the hand-over, so both loops carry the list rows (entry fold on demand, back edge) over the bare variable `m`; nothing is held at either exit
// Pre-registered from record 0071 item 8 and the re-read's e3_nested_handover.c (verified), before any run in the tests tree; verifies in both modes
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

void f(void)
{
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 2)
  CERASTES_DECREASES(2 - k)
  while (k < 2) {
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 3)
    CERASTES_DECREASES(3 - i)
    while (i < 3) {
      struct node *m = NULL;
      consume(m);
      i++;
    }
    k++;
  }
}
