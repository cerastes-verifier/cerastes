// expect: rejected cerastes-unsupported_declaration @ L20
// mode: c23, c++20
// twin: tests/memory/static_local_ext_owning_not_handed_out_pointer.c
// Pins: record 0076 item 8 (A) (M8): handed out by type: the wrapper returns an `int**` under `owns(*r)`, so the `owning` `static` pointer is handed out and refused
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int** get(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r));

int** wrap(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r))
{
  return get();
}

int use(void)
{
  CERASTES_OWNING static int* c = NULL;  // <- here
  int** p = get();
  free(c);
  c = NULL;
  return p == NULL;
}
