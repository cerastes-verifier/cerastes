// expect: error permission @ L44
// mode: c23, c++20
// twin: tests/memory/own_via_cond_later_use_mended.c
// Pins: LISTED LIMIT (0073 item 19, 'What can newly fail'): in a function with a written step, a call whose contract reads the node behind a read under a flag
// opens nothing and the node is closed where the flag is false: a correct program, `permission`
// Written after Audit U from its probes
// The written step is over a local node: a list parameter cannot stand beside the holder's block in one contract
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int head_value(const struct stack *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && s->head != NULL && cerastes_reads(*s->head))
    CERASTES_ENSURES(r, cerastes_reads(*s) && cerastes_reads(*s->head))
{
  return s->head->value;
}

int call_reads(struct stack *s, int have)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  if (s->head == NULL) {
    return 0;
  }
  struct node *x = (struct node *)malloc(sizeof(struct node));
  if (x == NULL) {
    abort();
  }
  x->next = NULL;
  x->value = 1;
  CERASTES_FOLD(cerastes_owns_block(x));
  CERASTES_UNFOLD(cerastes_owns_block(x));
  free(x);
  int v = have && s->head->value > 0;
  v = head_value(s);  // <- here
  return v;
}
