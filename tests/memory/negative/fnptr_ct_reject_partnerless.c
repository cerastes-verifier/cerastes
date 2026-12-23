// expect: rejected cerastes-unsupported_annotation @ L11
// expect: rejected cerastes-unsupported_annotation @ L15
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_heap.c
// Pins: record 0076 item 1 (0052 item 2a): a contract type is read as a contract without a body: a permission it gives on a parameter without having taken it, and a result it equates with a parameter beside an atom, are refused
#include <cerastes.h>
#include <stddef.h>

typedef void give_fn(int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(cerastes_owns(*p));  // <- here

typedef int *again_fn(int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(r, cerastes_owns(*r) && r == p);  // <- here

void use_give(give_fn *f, int *p)
    CERASTES_REQUIRES(f != NULL && cerastes_live(p))
{
  f(p);
}

void use_again(again_fn *g, int *p)
    CERASTES_REQUIRES(g != NULL && cerastes_live(p))
{
  int *q = g(p);
  (void)q;
}
