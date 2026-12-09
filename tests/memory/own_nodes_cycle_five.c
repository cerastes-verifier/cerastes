// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 1, 2 and 10 (a cycle of FIVE structures, defined in REVERSE order: `r5` first with forward declarations of the rest; Audit C issue 1: the suite stopped at three): five node predicates nest in a ring, five disposers call each other (one recursion cycle through five predicates, each with the implied instance measure over its own parameter), and `hold_clear` disposes the ring through a holder's link `top` (the owner's item 2, a link whose pointee is the third node) and stores NULL
// Pre-registered from Audit C (build/m4.5f5/s3/auditor-report-3.md, issue 1; probe q1_cyc5.c in /tmp/claude-1000/s/204128943183/scratchpad/audit-c/) (c3 verified it), before any run in the suite, before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct r1;
struct r2;
struct r3;
struct r4;
struct r5;

struct r5 {
  int v;
  CERASTES_OWNING struct r1 *next;
};

struct r4 {
  CERASTES_OWNING struct r5 *next;
  int v;
};

struct r3 {
  CERASTES_OWNING struct r4 *next;
  int v;
};

struct r2 {
  int v;
  CERASTES_OWNING struct r3 *next;
};

struct r1 {
  CERASTES_OWNING struct r2 *next;
  int v;
};

struct hold {
  CERASTES_OWNING struct r3 *top;
  int n;
};

void d1(struct r1 *p)
    CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p));

void d2(struct r2 *p)
    CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p));

void d3(struct r3 *p)
    CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p));

void d4(struct r4 *p)
    CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p));

void d5(struct r5 *p)
    CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p));

void d1(struct r1 *p)
    CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p))
{
  if (p != NULL) {
    d2(p->next);
    free(p);
  }
}

void d2(struct r2 *p)
    CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p))
{
  if (p != NULL) {
    d3(p->next);
    free(p);
  }
}

void d3(struct r3 *p)
    CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p))
{
  if (p != NULL) {
    d4(p->next);
    free(p);
  }
}

void d4(struct r4 *p)
    CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p))
{
  if (p != NULL) {
    d5(p->next);
    free(p);
  }
}

void d5(struct r5 *p)
    CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p))
{
  if (p != NULL) {
    d1(p->next);
    free(p);
  }
}

void hold_clear(struct hold *h)
    CERASTES_REQUIRES(cerastes_owns_block(h))
    CERASTES_ENSURES(cerastes_owns_block(h))
{
  d3(h->top);
  h->top = NULL;
}
