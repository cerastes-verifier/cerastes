// expect: error leak @ L51
// mode: c23, c++20
// twin: tests/memory/own_nodes_payload_beside_links.c
// Pins: 0073 item 12 (the payload of a node of a mutual cycle is a top-level token once the node is open): `pp_dispose` frees the node but not its `plain`: one `leak` at the closing brace of `pp_dispose`
// Pre-registered from record 0073 item 12, one error at the closing brace of `pp_dispose` (UNSURE: the line is that brace, not `main`'s) . RESHAPED after the first run (a reshape, not a re-expectation: the cause and the categories are unchanged): the C++ front end warned `#550-D variable was set but never used` on the local the twin kept only for a `(void)` cast; the unused load and its cast are dropped (as own_nodes_shelf_entries_leak.c does), so every expected line is recomputed from the markers, before any run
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
    qq_dispose(p->q);
    free(p);
  }
}  // <- here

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
