// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 18, question 1212: a lemma reads `s->head->value` from a holder, with both cells named by `cerastes_reads`: a holder's chain is not opened in a lemma, so it verifies as before S13
// Registered in S13 (question 1212) from a run on the frozen base 76b9c7b7ae; verifies in both modes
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
