// expect: rejected cerastes-unsupported_type @ L21
// expect: rejected cerastes-unsupported_type @ L26
// expect: rejected cerastes-unsupported_type @ L31
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_permissions.c
// Pins: record 0076 item Not built: `must_init`, `owning` and `not_invalidating` in a contract type's parameter list, refused where a pointer to the type is used
#include <cerastes.h>
#include <stddef.h>

typedef void fill_fn(int *p CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p));

typedef void sink_fn(int *p CERASTES_OWNING)
    CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p));

typedef void keep_fn(int *p CERASTES_NOT_INVALIDATING)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p));

int use_fill(fill_fn *f)  // <- here
{
  return f != NULL;
}

int use_sink(sink_fn *f)  // <- here
{
  return f != NULL;
}

int use_keep(keep_fn *f)  // <- here
{
  return f != NULL;
}
