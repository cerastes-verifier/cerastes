// expect: error leak @ L21
// mode: c23, c++20
// twin: tests/memory/own_list_loop_continue_open.c
// Pins: 0071 item 8 and Audit B's loop note, the leak twin of own_list_loop_continue_open.c (Audit C SF2): a `continue` that advances `n` but skips the `free`: the node just left is held by nobody (its block is still in the heap and the loop's instance is over the new `n`), so the back edge the `continue` jumps to meets the leak row: `leak`, reported at the START of the loop statement (Audit C N4: a back-edge leak in a loop with a `continue` has no body brace to stand at; the start is the first attribute in C++ and the keyword in C23, so the attribute and the keyword are written on ONE line here and the line is the same in both modes)
// Pre-registered: record 0071 items 8 and 12 and 0070 audit D (continue met the leak rows), before any run; one error: `leak` at the loop (FIRST-RUN CORRECTION, question 160: the first draft had the invariant on its own line and expected the `while` line; the C++ run reported the invariant's line, the C23 run the `while`: the layout was changed, not the category)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void cont_dispose(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n)) while (n != NULL) {  // <- here
    struct node *next = n->next;
    if (n->value == 0) {
      n = next;
      continue;
    }
    free(n);
    n = next;
  }
}
