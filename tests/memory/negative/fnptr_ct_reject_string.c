// expect: rejected cerastes-unsupported_annotation @ L9
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_permissions.c
// Pins: record 0076 item Not built: `cerastes_string` in a contract type's contract (a function without a body may have it, a type may not yet)
#include <cerastes.h>
#include <stddef.h>

typedef size_t length_fn(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))  // <- here
    CERASTES_ENSURES(r, cerastes_string(s));

int use(length_fn *f)
{
  return f != NULL;
}
