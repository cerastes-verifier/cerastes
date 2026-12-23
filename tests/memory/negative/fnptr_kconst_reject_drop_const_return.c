// expect: rejected cerastes-unsupported_expression @ L15
// expect: frontend-warning bad_return_value_type @ L15
// mode: c23
// twin: tests/memory/fnptr_kconst_pass_table.c
// Pins: 749 advisor (g): `return t;` of a `K *const *` as a `K **`: C's front end only warns, the back end refuses (pre-registered before Part R's code)
// c-only: C's front end only warns and the back end refuses; in C++ it is the front end's error, pinned in fnptr_kconst_reject_drop_const_return_cpp.cpp
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static unop *drop(unop const *t)
{
  return t;  // <- here  // <- also
}

int use(void)
{
  return drop(NULL) != NULL;
}
