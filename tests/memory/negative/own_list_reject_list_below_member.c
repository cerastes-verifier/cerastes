// expect: rejected cerastes-unsupported_annotation @ L23
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 4 (home M8): a block site over a structure whose owning member points to a structure that holds a list (`struct holder { owning struct stack *s; }`): the list is below the first owning member, so no list instance covers it
// Pre-registered from record 0071 item 4 and edg-backend report 6's probe a2/p/list_below_member.c ("the block of `s` is closed over a structure that holds a list (a list below the first owning member: M8, record 0071 item 4)"), before any run on the lifted build; one rejection at the atom; UNSURE: the line (the atom, as the other site pins)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

struct holder {
  CERASTES_OWNING struct stack *s;
};

void f(struct holder *h)
    CERASTES_REQUIRES(cerastes_owns_block(h))  // <- here
{
}
