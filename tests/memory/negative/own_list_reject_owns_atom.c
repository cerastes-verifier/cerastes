// expect: rejected cerastes-unsupported_annotation @ L19
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 4 (home M8): `cerastes_owns(*s)` over a structure that holds a list: only the plain block site closes a list leaf
// Pre-registered from record 0071 item 4, before any run; one rejection at the atom
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void touch(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns(*s))  // <- here
{
  (void)s;
}
