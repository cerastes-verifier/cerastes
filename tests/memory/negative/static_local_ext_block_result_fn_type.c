// expect: rejected cerastes-unsupported_declaration @ L16
// mode: c23, c++20
// twin: tests/memory/static_local_ext_block_borrowed.c
// Pins: record 0076 item 19 (question 824): the local is handed out and the `ensures` of a function type gives `owns_block(r)`, so `fnptr_ext` of the type brings it: a block site that is rooted at no parameter and no global. The other file of `get` has `static int *mine(void) { return where(); }`, so the caller takes `s` for a block of its own and `CERASTES_CHECK(*q == 3)` verified where the binary holds 5
// Pre-registered from record 0076 item 19 as Part S2 rewrites it, before its code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef int* getter_fn(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r));

int* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int s;
  return &s;
}

int* use(getter_fn* get)
    CERASTES_REQUIRES(get != NULL)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r))
{
  int* q = where();
  int* p = get();
  *q = 3;
  *p = 5;
  CERASTES_CHECK(*q == 3);
  return p;
}
