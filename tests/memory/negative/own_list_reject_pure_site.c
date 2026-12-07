// expect: rejected cerastes-pure_function @ L18
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 4 (home M8, "a getter or a `pure` function over such a list"): a `pure` function whose `requires` is the converted site `n == NULL || cerastes_owns_block(n)` over a list node; the list instance is never built in a `pure` function, so no getter reads one (edg-backend report 6, trap 6 readers 1, 2 and 5)
// Pre-registered from record 0071 item 4 and edg-backend report 6's probe a2/p/pure_fn.c ("cannot be read as a pure function"), before any run on the lifted build; one rejection at the function's line (the whole function is on one line); UNSURE: the tag and the line are the probe's message, not an observed line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

CERASTES_PURE int g(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) { return 1; }  // <- here
