// expect: rejected cerastes-unsupported_expression @ L27
// expect: rejected cerastes-unsupported_expression @ L33
// expect: rejected cerastes-unsupported_expression @ L45
// expect: rejected cerastes-unsupported_expression @ L53
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_types_same.c
// Pins: record 0076 item 3: the pointee type of `K **` is compared too: the front end takes `limit_fn **` for `int (**)(int)` and another contract type's address without a word, and a store through either would give a cell a value of the wrong type (UNSURE: the tag; `annotation_mismatch` or `unsupported_type` would also be a sound refusal, a verified run would not)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int first_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

typedef int other_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

static int take_plain(int (**pp)(int x))
{
  return pp != NULL;
}

int as_argument(first_fn *f)
{
  first_fn *p = f;
  return take_plain(&p);  // <- here
}

int as_initializer(first_fn *f)
{
  first_fn *p = f;
  int (**pp)(int) = &p;  // <- here
  return pp != NULL;
}

struct slot {
  first_fn *f;
};

int as_member_address(struct slot *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(r, cerastes_owns(*s))
{
  other_fn **pp = &s->f;  // <- here
  return pp != NULL;
}

int as_store(first_fn **pp, int (*g)(int))
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(r, cerastes_owns(*pp))
{
  *pp = g;  // <- here
  return 0;
}
