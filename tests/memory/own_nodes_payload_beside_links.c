// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 1, 2, 8 and 10 (Audit C's ask, the parked own_nodes_reject_payload_beside_links.c: a payload beside the links of a mutual-cycle node): `pp` owns a `qq` (the cycle: `pp` and `qq` are nodes) and a `plain` (a payload: a structure that is not a node, no owning member): its predicate holds the link's unit and the payload's block clause, nested in `qq`'s; `pp_make` folds the node with an empty `qq` instance and the payload's rows; `pp_dispose` and `qq_dispose` are a recursion cycle through two node predicates (the implied instance measures), the record's block freed from the open node
// Pre-registered from record 0073 items 1, 2, 8, 10 and Audit C (build/m4.5f5/s3/auditor-report-3.md, issue 1; the parked test was `rejected unsupported_annotation @ the member pay, naming Part P`), before any run, before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct qq;

struct plain {
  int x;
};

struct pp {
  CERASTES_OWNING struct qq *q;
  CERASTES_OWNING struct plain *pay;
};

struct qq {
  CERASTES_OWNING struct pp *p;
};

struct pp *pp_make(void)
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct pp *p = (struct pp *)malloc(sizeof(struct pp));
  if (p == NULL) {
    abort();
  }
  struct plain *pl = (struct plain *)malloc(sizeof(struct plain));
  if (pl == NULL) {
    abort();
  }
  pl->x = 1;
  p->q = NULL;
  p->pay = pl;
  return p;
}

void qq_dispose(struct qq *q)
    CERASTES_REQUIRES(q == NULL || cerastes_owns_block(q));

void pp_dispose(struct pp *p)
    CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p))
{
  if (p != NULL) {
    struct plain *pay = p->pay;
    free(pay);
    qq_dispose(p->q);
    free(p);
  }
}

void qq_dispose(struct qq *q)
    CERASTES_REQUIRES(q == NULL || cerastes_owns_block(q))
{
  if (q != NULL) {
    pp_dispose(q->p);
    free(q);
  }
}

int main(void)
{
  struct pp *p = pp_make();
  pp_dispose(p);
  return 0;
}
