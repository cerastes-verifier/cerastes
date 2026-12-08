// expect: rejected cerastes-unsupported_statement @ L23
// mode: c23, c++20
// twin: tests/memory/own_list_loop_dispose.c
// Pins: 0071 item 11 (home M8): `stack_dispose`'s loop reads the header (`s->head`) inside the loop: the loop uses the site's pointer variable `s`, which is not the argument of an instance of its invariants, so the site could not stay in the frame: `unsupported_statement` at the loop (the holders rule's existing text)
// Pre-registered from record 0071 item 11, before any run; one rejection: `unsupported_statement` at the `while`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void stack_dispose_uses_s(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
{
  struct node *n = s->head;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {  // <- here
    struct node *next = n->next;
    free(n);
    n = next;
    if (s->head == NULL) {
      abort();
    }
  }
  free(s);
}
