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
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_reads(*s->head) && s->head->value == 1)
    CERASTES_ENSURES(cerastes_reads(*s) && cerastes_reads(*s->head))
{
  CERASTES_CHECK(s->head->value == 1);
})
