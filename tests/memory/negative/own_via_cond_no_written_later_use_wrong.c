// expect: error check @ L34
// mode: c23, c++20
// twin: tests/memory/own_via_cond_no_written_later_use.c
// Pins: 0073 item 19, 'Where': a claim about the result of the call that reads the node, which its contract does not give
// Written after Audit U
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
  int v = have && s->head->value > 0;
  v = head_value(s);
  CERASTES_CHECK(v == 0);  // <- here
  return v;
}
