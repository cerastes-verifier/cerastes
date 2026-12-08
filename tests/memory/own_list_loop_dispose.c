// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 items 5, 8, 10 and 12 (the consumer's two dispose loops, port.md): `nodes_dispose`'s loop over a parameter whose `requires` is item 5's instance, and `stack_dispose`'s over a local loaded from `s->head` beside the site `cerastes_owns_block(s)` (item 11: the loop does not use `s`, so the site stays in the frame and `free(s)` finds the block whole); the invariant `n == NULL || cerastes_owns_block(n)` is the list instance over `n`, the measure is IMPLIED (exactly one list instance in the invariants, no `decreases`: the list `n` owns gets shorter), the `unfold` before `n->next` and `free(n)` is inserted (item 6), the entry and the back edge fold on demand (no-ops here), the null instance left at the exit is exempt from the leak row; `main` builds a stack of two and disposes it
// Pre-registered from record 0071 items 5, 10, 11 and port.md (S58 (a), (m): both verify, 3.8 to 5.9 s), before any run; verifies in both modes once Part C lands (until then the loop is refused: check.cpp's predicate loop in a program with a list predicate, naming Part C)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

struct stack *create_stack(void)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->head == NULL)
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) {
    abort();
  }
  s->head = NULL;
  return s;
}

void stack_push(struct stack *s, int value)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s) && s->head != NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = s->head;
  n->value = value;
  s->head = n;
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

int main(void)
{
  struct stack *s = create_stack();
  stack_push(s, 10);
  stack_push(s, 20);
  stack_dispose(s);
  return 0;
}
