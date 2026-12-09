// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 14 (D7; the program of the retired pin negative/own_list_reject_loop_site_handover.c, whose form now verifies): a loop whose body declares a holder `s`, allocates it, fills `s->head = NULL` and hands it to `stack_dispose` by its block site: the call's fold on demand stands over the LOADED leaf `s->head` (null here), makes its own empty instance first, and the loop is a predicate loop by item 8's trigger (its invariant holds integers only); nothing is held at the back edge
// Pre-registered from record 0073 item 14 and F3, before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void stack_dispose(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
{
  struct node *n = s->head;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
  free(s);
}

void g(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    struct stack *s = (struct stack *)malloc(sizeof(struct stack));
    if (s == NULL) {
      abort();
    }
    s->head = NULL;
    stack_dispose(s);
    i++;
  }
}
