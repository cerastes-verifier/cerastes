// expect: rejected cerastes-unsupported_declaration @ L11
// mode: c23
// c-only: the rule is for C: in C++ an `inline` function has one definition
// twin: tests/memory/static_local_ext_inline_static.c
// Pins: a C `inline` function with external linkage that gives a block. Another file has the external definition of `get`, which returns the address of `s` that the first call of `where` stored in `*addr`: `CERASTES_CHECK(s == 3)` verified where `s` is 5
// Written for record 0076 item 8 (questions 835) before the code stood (test-mutator-c)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

inline int* get(void)  // <- here
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  int* p = (int*)calloc(1, sizeof(int));
  return p;
}

int* where(int** addr, int* seen)
    CERASTES_REQUIRES(cerastes_owns(*addr) && cerastes_owns(*seen))
    CERASTES_ENSURES(r, cerastes_owns(*addr) && cerastes_owns(*seen) && *seen == 3 && (r == NULL || cerastes_owns_block(r)))
{
  static int s;
  int* g = get();
  s = 3;
  if (g != NULL)
  {
    *g = 5;
    CERASTES_CHECK(s == 3);
  }
  *seen = s;
  *addr = &s;
  return g;
}
