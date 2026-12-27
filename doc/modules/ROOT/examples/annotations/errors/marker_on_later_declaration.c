// expect: rejected attr_must_also_appear_in_first_declaration @ L9
// mode: c23, c++20
// The marker stands on the first declaration: this one comes after a plain prototype.
// tag::bad[]
#include <cerastes.h>

int twice(int x);

CERASTES_PURE int twice(int x) // <- error
{
  return x;
}
// end::bad[]
