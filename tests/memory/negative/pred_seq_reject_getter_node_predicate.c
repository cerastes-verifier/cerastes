// expect: rejected cerastes-pure_function @ L18
// mode: c23, c++20
// twin: tests/memory/pred_seq_getter_list.c
// Pins: 0074 item 8 and 0073 items 5, 10 (home M8, "a getter or a sequence over a predicate cerastes writes"): a sequence-valued `pure` function whose `requires` is the written instance of a list a block site owns is no getter (as own_list_reject_getter_over_list_param.c, with a sequence result); the same message as the integer one
// Pre-registered from record 0074 (Part B), before any run: one rejection: `pure_function` at the function's line (edg-backend report 2, probe g_owns_list.c)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

CERASTES_PURE cerastes_seq(int) vals(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) { return cerastes_seq_empty(int); }  // <- here
