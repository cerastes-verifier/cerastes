// expect: error leak @ L93
// mode: c23, c++20
// twin: tests/memory/own_nodes_cycle_five.c
// Pins: 0073 item 12 (leaks across a ring of five): `d4` frees the node without disposing its `r5` list: the list's instance is held at the end of `d4`: one `leak` at the closing brace (the nodes `p` owns); one of the three faults of the audit's q1_cyc5_bad.c (the others, a missing fold at a call and a call on the same instance, are covered by own_nodes_items_dispose_twice.c and own_nodes_folder_dispose_self.c)
// Pre-registered from Audit C (build/m4.5f5/s3/auditor-report-3.md, issue 1; probe q1_cyc5_bad.c in /tmp/claude-1000/s/204128943183/scratchpad/audit-c/) (c3 reported `leak` at d4's closing brace among its faults), before any run in the suite; one error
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
    free(p);
  }
}  // <- here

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
