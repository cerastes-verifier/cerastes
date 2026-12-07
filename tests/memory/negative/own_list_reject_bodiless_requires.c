// expect: rejected cerastes-unsupported_annotation @ L19
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 4 (home M8): a function without a body in the file whose `requires` is a block site over a stack
// Pre-registered from record 0071 item 4, before any run; one rejection at the bodiless contract's clause; UNSURE: reported at the clause or only where it is called
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void consume(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s));  // <- here

void caller(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
{
  consume(s);
}
