// expect: rejected cerastes-unsupported_declaration @ L24
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_static_struct_not_handed_out.c
// Pins: R8: a `static` structure with a table, handed out: an output of type `K **` could be an element
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop_fn(int);

struct ops
{
  unop_fn *tab[2];
  int n;
};

unop_fn **get(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r));

struct ops *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct ops s;  // <- here
  unop_fn **q = get();
  if (q != NULL)
  {
    *q = NULL;
  }
  return &s;
}
