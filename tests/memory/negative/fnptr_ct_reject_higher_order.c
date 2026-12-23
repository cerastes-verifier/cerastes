// expect: rejected cerastes-unsupported_type @ L17
// expect: rejected cerastes-unsupported_type @ L22
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_values.c
// Pins: record 0076 item Not built: a contract type whose parameter, or whose result, is a function pointer
#include <cerastes.h>
#include <stddef.h>

typedef int apply_fn(int (*g)(int), int x)
    CERASTES_REQUIRES(g != NULL);

typedef int (*step_ptr)(int);

typedef step_ptr pick_fn(int x)
    CERASTES_REQUIRES(x >= 0);

int use_apply(apply_fn *f)  // <- here
{
  return f != NULL;
}

int use_pick(pick_fn *f)  // <- here
{
  return f != NULL;
}
