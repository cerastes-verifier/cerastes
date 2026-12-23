// expect: rejected cerastes-unsupported_attribute @ L12
// expect: rejected cerastes-unsupported_type @ L14
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_values.c
// Pins: record 0076 item 1 (M8): a GNU type attribute on a second typedef copies the function type with its contract to an entry no typedef of the unit wrote: refused, never read as a plain type
#include <cerastes.h>
#include <stddef.h>

typedef int limit_fn(int *p)
    CERASTES_ENSURES(r, r >= 0);

typedef limit_fn copy_fn __attribute__((nonnull));  // <- here

int use(copy_fn *f)  // <- here
{
  return f != NULL;
}
