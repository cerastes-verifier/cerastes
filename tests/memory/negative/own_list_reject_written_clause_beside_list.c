// expect: rejected cerastes-unsupported_annotation @ L20
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 4 and deviation D8 (home M4.8, the whole-object merge): a written clause on a non-list owning sibling (`s->x == NULL || cerastes_owns_block(s->x)`) beside an owning list member is refused at the written atom, not merged: the merge would drop the list instance (edg-backend report 6 section 3, probes two_owning_written*.c, which D8 turned from a silent drop into this refusal)
// Pre-registered from deviation D8 (the coordinator's message) and edg-backend report 6's probe a2/p/two_owning_written.c, before any run on the lifted build; one rejection at the `requires` line that holds the written clause (the `ensures` is left out so that no second atom is reported); UNSURE: the tag and that exactly one error is printed
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct s2 {
  CERASTES_OWNING struct node *list;
  CERASTES_OWNING int *x;
};

void touch(struct s2 *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && (s->x == NULL || cerastes_owns_block(s->x)))  // <- here
{
  (void)s;
}
