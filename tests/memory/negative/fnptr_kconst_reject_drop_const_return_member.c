// expect: error lifetime @ L20
// expect: error null-dereference @ L20
// expect: error lifetime @ L25
// expect: frontend-warning bad_return_value_type @ L20
// mode: c23
// twin: tests/memory/fnptr_kconst_pass_table.c
// Pins: 749 (Audit R, S1): `&ps->cb` of a `const` structure returned as a `K **`: C's front end only warns, the back end refuses.  Since record 0078 item 3 (S15, question 1522): the conversion is read; the callee has no contract and is passed `NULL`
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
  return &ps->cb;
}

int use(void)
{
  return launder(NULL) != NULL;
}
