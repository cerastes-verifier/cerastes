// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 10 (question 557, the written form): `CERASTES_DECREASES(n == NULL || cerastes_owns_block(n))`, that same instance alone, is the measure `decreases P(n)`: the two spellings one meaning (nodes_dispose in own_list_loop_dispose.c verifies with it implied); written after the invariant, before it (`invariant_holds_instance` reads the loop's invariants whatever the order of the attributes) and in `stack_dispose`'s loop
// Pre-registered from record 0071 item 10 and the carried `invariant_holds_instance`, before any run; verifies in both modes once Part C lands (the written spelling is read as the list instance, a `decreases` clause that the reader read as `a permission atom in a termination measure` until then)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void nodes_dispose_inv_first(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  CERASTES_DECREASES(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

void nodes_dispose_dec_first(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_DECREASES(n == NULL || cerastes_owns_block(n))
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

void stack_dispose_written(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
{
  struct node *n = s->head;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  CERASTES_DECREASES(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
  free(s);
}
