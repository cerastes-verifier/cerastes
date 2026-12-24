// expect: error check @ L22
// mode: c23, c++20
// twin: tests/memory/own_via_lemma_holder.c
// Pins: question 1212: the fact about the value is missing from the lemma's `requires`, so the `check` through the holder's chain is false for some value
// Registered in S13 (question 1212) before any run; 1 error(s): `check` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

CERASTES_LEMMA(void head_small(const struct stack *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_reads(*s->head))
    CERASTES_ENSURES(cerastes_reads(*s) && cerastes_reads(*s->head))
{
  CERASTES_CHECK(s->head->value == 1);  // <- here
})
