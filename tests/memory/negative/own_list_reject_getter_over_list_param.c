// expect: rejected cerastes-pure_function @ L18
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 4 (home M8, "a getter or a `pure` function over such a list"): a `pure` getter over a stack, `requires(cerastes_owns_block(s))` and a body that reads `s->head`; the list a block site owns is no getter's instance (edg-backend report 6, trap 6 readers 3, 4 and 7)
// Pre-registered from record 0071's M8 list and edg-backend report 6 section 1 (the report names the test but has no probe file: this shape is the record's, not a probe's), before any run on the lifted build; one rejection at the function's line; UNSURE: the tag (`pure_function`, by pure_fn.c's message) and the line (the function's name line, the whole function on one line)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

CERASTES_PURE int has_head(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) { return s->head != NULL; }  // <- here
