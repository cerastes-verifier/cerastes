// expect: error lifetime @ L25
// expect: error permission @ L26
// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 7 (Audit A's N6; 0055 item 4's exemption for every owning field): a store through an alias of the owning member (`struct node **pp = &s->head; *pp = m;`) gets no value row; the hand-over's rows report it: `permission` at the return ("returns without owning the whole allocation `s->head` points to")
// Pre-registered from Audit A (build/m4.5f4/s1/auditor-report-A-1.md) and the fixes' reports (il-analyst report 7, edg-backend report 9), before any run on the fixed build; one error: `permission` at the closing brace; UNSURE: a `lifetime` at the store for the unheld `m` may also be reported First-run correction (question 160), confirmed by the orchestrator; record 0071 item 4 (an unset or unheld leaf also fails its separation row); also the existing `lifetime` rule: the build also reports the existing `lifetime` at the store `*pp = m` (the unheld pointer parameter `m` is used); two errors, one cause; `cerastes_live(m)` is refused beside a list instance; the expect lines moved by one for the added line (the `lifetime` at the store L24, the `permission` at the closing brace L25). Second first-run correction (same confirmation): the build reports TWO `permission` errors at the return, the separation row of the list `s->head` owns ("promises the list `s->head` owns on return, but it may share a block with a block site of the `ensures`": the unheld `m` may be the block of `s`) and the hand-over row ("returns without owning the whole allocation `s->head` points to"); one more expect line, so the lines move by one again (store L25, return L26).
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void store_alias(struct stack *s, struct node *m)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head == NULL)
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct node **pp = &s->head;
  *pp = m;
}  // <- here
