// expect: rejected cerastes-unsupported_declaration @ L16
// mode: c23, c++20
// twin: tests/memory/static_local_ext_block_borrowed.c
// Pins: record 0076 item 19 (question 824): the local is handed out and the result of `get` is `ref_to_uninit` and comes with its block: a block site that is rooted at no parameter and no global. The other file of `get` has `int *get(void) { return where(); }`, so the caller takes `s` for a block of its own and `CERASTES_CHECK(*q == 3)` verified where the binary holds 5
// Pre-registered from record 0076 item 19 as Part S2 rewrites it, before its code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_REF_TO_UNINIT int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r));

int* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int s;
  return &s;
}

int* use(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r))
{
  int* q = where();
  int* p = get();
  *p = 5;
  *q = 3;
  *p = 5;
  CERASTES_CHECK(*q == 3);
  return p;
}
