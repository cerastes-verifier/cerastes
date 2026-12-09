// expect: error permission @ L31
// expect: error permission @ L31
// mode: c23, c++20
// twin: tests/memory/own_list_pair.c
// Pins: 0073 item 6 (Audit AL note 10: the later instance's null fold over a LOADED leaf reads the leaf's cell with no `perm(...) > none` conjunct): a call whose clause list holds two list instances, the second the closure's instance over `b->head` of a block site the caller does NOT hold (`both(s, u)`, the caller holds only `s`): the first site's rows hold, the second site's rows fail at the call: a user category at the call, never an `internal` error or a row with no source line
// Pre-registered from record 0073 item 6 and the auditor's note 10 (build/m4.5f5/s1/auditor-report-4.md), before any run; UNSURE: which categories the second site's rows report at the call (the registration is `permission`) First-run correction (question 160): the build prints two `permission` errors at the call and nothing else (no `internal` error, no row without a source line): "calls `both`, which needs to own the whole allocation `u` points to, without owning it" and "passes `s` and `u` to `both`, which needs to own the whole allocation of both, but they may be the same object"; the second `permission` expect line was added, so the call moved from L30 to L31.
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void both(struct stack *a, struct stack *b)
    CERASTES_REQUIRES(cerastes_owns_block(a) && cerastes_owns_block(b))
    CERASTES_ENSURES(cerastes_owns_block(a) && cerastes_owns_block(b))
{
  (void)a;
  (void)b;
}

void caller(struct stack *s, struct stack *u)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  both(s, u);  // <- here
}
