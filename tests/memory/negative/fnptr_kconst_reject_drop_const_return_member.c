// expect: rejected cerastes-unsupported_expression @ L20
// expect: frontend-warning bad_return_value_type @ L20
// mode: c23
// twin: tests/memory/fnptr_kconst_pass_table.c
// Pins: 749 (Audit R, S1): `&ps->cb` of a `const` structure returned as a `K **`: C's front end only warns, the back end refuses
// c-only: C's front end only warns; in C++ the conversion is the front end's error
#include <cerastes.h>
#include <stddef.h>

typedef int (*unop)(int);

struct s
{
  unop cb;
};

static unop *launder(const struct s *ps)
{
  // `unop const *` as `unop *`
  return &ps->cb;  // <- here  // <- also
}

int use(void)
{
  return launder(NULL) != NULL;
}
