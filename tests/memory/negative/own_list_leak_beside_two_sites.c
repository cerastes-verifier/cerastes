// expect: error leak @ L36
// (F1, record 0073 item 6: the `expect: error permission @ L36` line that stood here was record 0071's pair-row false alarm for two empty lists; removed, its line replaced by this comment so that no line moves)
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 items 4 and 12 (Audit A's SF1 shapes): a function whose `ensures` holds a stack and a node as block sites hands both back but also keeps a stack it made (`make_one`'s result): the leak rows of the unit with two sites (the tokens of both sites exempt, the list instances exempt by the leaves' values) report the extra stack and its list: `leak` at the closing brace
// Pre-registered from the viper_mutate.py run of the fixed build (report 9, new unkilled groups), before any run; one error or two `leak` errors at the closing brace (the extra block's token, the extra list); UNSURE: the count First-run correction (question 160, record 0071's listed limit): the build also reports the pair row's false alarm at the return ("promises the list `s->head` owns and the list `n->next` owns on return, but they may be for the same object": two empty lists at one return, which the record's listed limit names); the registered `leak` matched; the expect lines moved by one for the added line.
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

struct stack *make_one(void)
    CERASTES_ENSURES(r, cerastes_owns_block(r))
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) {
    abort();
  }
  s->head = NULL;
  return s;
}

void keep_both(struct stack *s, struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(n) && n->next == NULL)
    CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(n))
{
  struct stack *t = make_one();
  (void)t;
}  // <- here
