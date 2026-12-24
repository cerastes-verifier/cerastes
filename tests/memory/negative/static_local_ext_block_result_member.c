// expect: rejected cerastes-unsupported_declaration @ L21
// mode: c23, c++20
// twin: tests/memory/static_local_ext_block_borrowed.c
// Pins: record 0076 item 19 (question 824): the local is handed out and the `ensures` of `get` gives the block of a member of the structure that it returns by value: a block site that is rooted at no parameter and no global. The other file of `get` has `struct wrap get(void) { struct wrap w = {where()}; return w; }`, so the caller takes `s` for a block of its own and `CERASTES_CHECK(*q == 3)` verified where the binary holds 5
// Pre-registered from record 0076 item 19 as Part S2 rewrites it, before its code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct wrap
{
  int* p;
};

struct wrap get(void)
    CERASTES_ENSURES(r, r.p != NULL && cerastes_owns_block(r.p));

int* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int s;
  return &s;
}

struct wrap use(void)
    CERASTES_ENSURES(r, r.p != NULL && cerastes_owns_block(r.p))
{
  int* q = where();
  struct wrap w = get();
  *q = 3;
  *w.p = 5;
  CERASTES_CHECK(*q == 3);
  return w;
}
