// expect: rejected cerastes-unsupported_annotation @ L20
// expect: rejected cerastes-unsupported_annotation @ L21
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 4 (0069 item 4's rule, stated for the closure too): `must_init` on a parameter whose contract holds a stack's site
// Pre-registered from record 0071 item 4, before any run; one rejection at the clause that holds the site; UNSURE: the line (the marker's parameter or the clause) First-run correction (question 160): the build reports each clause that holds the site (the `requires` L20 and the `ensures` L21); record 0071 item 4 decides it ("any other source that covers a list leaf is unsupported_annotation at the atom": each atom is a source); expect lines moved by one for the added line.
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void stack_init(struct stack *s CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns_block(s))  // <- here (and the ensures below)
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  s->head = NULL;
}
