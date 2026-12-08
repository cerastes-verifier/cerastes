// expect: rejected cerastes-unsupported_annotation @ L22
// expect: rejected cerastes-unsupported_annotation @ L29
// expect: rejected cerastes-unsupported_annotation @ L36
// expect: rejected cerastes-unsupported_annotation @ L43
// mode: c23, c++20
// twin: tests/memory/own_list_borrow.c
// Pins: 0071 item 4 (home M8; Audit D SF4): a permission atom beside a list that a `cerastes_owns_block` site covers in one contract is refused (the list's unit holds the liveness cell): `cerastes_live`, `cerastes_reads`, `cerastes_owns` and a range (`cerastes_owns_range`) each beside the site `cerastes_owns_block(s)` of a stack whose nodes own the rest of the list; one rejection per clause (the instance's own refusal, negative/own_list_reject_permission_beside_instance.c, is record 0069 item 4's)
// Pre-registered from Audit D's probes (build/m4.5f4/s3/auditor-report-D-1.md SF4, p/c2_live_beside_site.c, c2_reads_beside_site.c, c2_range_beside_site.c) and record 0071 item 4, before any run in the suite; four rejections: `unsupported_annotation` at each `requires` clause
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void with_live(struct stack *s, int *q)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_live(q))  // <- here
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  (void)q;
}

void with_reads(struct stack *s, int *q)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_reads(*q))  // <- here
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  (void)q;
}

void with_range(struct stack *s, int *q)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_range(q, 2))  // <- here
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  (void)q;
}

void with_owns(struct stack *s, int *q)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns(*q))  // <- here
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  (void)q;
}
