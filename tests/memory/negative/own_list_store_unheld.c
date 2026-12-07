// expect: error permission @ L22
// expect: error lifetime @ L22
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 7: `stack_smash` stores a pointer it does not hold (the parameter `m`: not the start of a block the function holds, no list it holds) into the owning member
// Pre-registered from record 0071 item 7, before any run; one error: `permission` at the store ("owning field `s->head` receives a pointer that is neither the start of a block the function holds nor a list it holds"); the stack was empty, so nothing else is left over, and the block is freed First-run correction (question 160): the build also reports today's `lifetime` error at the store (an unheld pointer parameter is used: "uses `m` after the object it points to may have ended"), two errors at one line, one cause (`m` is not held); the orchestrator's alternative, giving `m` liveness with `cerastes_live(m)`, is refused by record 0071 item 4 (a permission atom beside a list instance in one contract: `unsupported_annotation`, probed), and so is `cerastes_reads(v->p)` through a second parameter. The expect lines moved by one for the added line.
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void stack_smash(struct stack *s, struct node *m)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head == NULL)
{
  s->head = m;  // <- here
  free(s);
}
