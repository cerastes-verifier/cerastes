// expect: rejected cerastes-unsupported_declaration @ L17
// mode: c23
// c-only: vlibc's allocations are refused in C++ until M7
// twin: tests/memory/static_local_ext_block_borrowed.c
// Pins: record 0076 item 19 (question 824): the local is handed out and the block of the result of `get` is one of the library (`owns_vlibc_block`): a block site that is rooted at no parameter and no global. The other file of `get` has `int *get(void) { return where(); }`, so the caller takes `s` for a block of its own and `CERASTES_CHECK(*q == 3)` verified where the binary holds 5
// Pre-registered from record 0076 item 19 as Part S2 rewrites it, before its code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_vlibc_block(r));

int* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int s;
  return &s;
}

int* use(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_vlibc_block(r))
{
  int* q = where();
  int* p = get();
  *q = 3;
  *p = 5;
  CERASTES_CHECK(*q == 3);
  return p;
}
