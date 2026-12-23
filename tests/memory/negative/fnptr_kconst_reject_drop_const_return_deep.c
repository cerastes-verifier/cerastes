// expect: rejected cerastes-unsupported_expression @ L15
// expect: frontend-warning bad_return_value_type @ L15
// mode: c23
// twin: tests/memory/fnptr_kconst_pass_table.c
// Pins: 749 (Audit R, S1): a `K **const *` returned as a `K ***` loses the `const` one level down: the back end refuses
// c-only: C's front end only warns; in C++ the conversion is the front end's error
#include <cerastes.h>
#include <stddef.h>

typedef int (*unop)(int);

static unop ***launder(unop *const *pp)
{
  // the cells `pp` leads to are `const`
  return pp;  // <- here  // <- also
}

int use(void)
{
  return launder(NULL) != NULL;
}
