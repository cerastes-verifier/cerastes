// expect: error permission @ L15
// mode: c23, c++20
// twin: tests/memory/result_owns_null_guard.c
// Pins: a `return` outside every loop hands back the address of an automatic local, whose lifetime ends at that `return`: `permission`, because the local's cell is exhaled before the `ensures` asks for `*r`. This is what catches a lowering that drops the local's scope-exit `exhale` at a `return`, which no lint rule reads
// Pre-registered from the S12 test-mutator's report 4 (no existing test catches the drop at a `return` statement), before this file's first run: one error, permission, at the marked line
#include <cerastes.h>
#include <stddef.h>

int *maybe(int c)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r))
{
  int x = 3;
  if (c != 0) {
    int *p = &x;
    return p;  // <- here
  }
  return NULL;
}
