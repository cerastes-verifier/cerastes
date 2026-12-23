// expect: rejected incompatible_param @ L21
// expect: rejected bad_initializer_type @ L26
// expect: rejected incompatible_assignment_operands @ L32
// mode: c23, c++20
// twin: tests/memory/fnptr_kconst_pass_table.c
// Pins: 749 advisor (g): `K **` taken from a `K *const *` by an argument, an initializer and an assignment: the front end's error
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int take(unop *q)
{
  return q != NULL;
}

int as_argument(unop const *t)
{
  return take(t);  // <- here
}

int as_initializer(unop const *t)
{
  unop *q = t;  // <- also
  return q != NULL;
}

int as_assignment(unop const *t, unop *q)
{
  q = t;  // <- third
  return q != NULL;
}
