// expect: rejected cerastes-unsupported_expression @ L11
// expect: rejected cerastes-unsupported_expression @ L19
// expect: rejected cerastes-unsupported_expression @ L23
// expect: rejected cerastes-unsupported_expression @ L27
// expect: rejected cerastes-side_effect_not_evaluated @ L32
// twin: tests/scalar/array_bound_constant_unevaluated.cpp
// Pins: record 0020, question 1608, the forms that call the lambda: a `case` label, an array bound (under `sizeof` too) and a `static_assert` are refused as the call, `noexcept` as the call's side effect (item 4)
#include <cerastes.h>

int case_label(int n) {
  switch (n) { case ([] { return 3; })(): return 1; default: break; }  // <- here
  return 0;
}

int local_bound()
    CERASTES_ENSURES(r, r == 0)
{
  // the bound is folded: nothing of the lambda is left in the body
  [[maybe_unused]] int a[([] { return 3; })()] = {};  // <- here
  return 0;
}

static_assert(([] { return 3; })() == 3);  // <- here

int under_sizeof()
{
  return (int)sizeof(int[([] { return 3; })()]);  // <- here
}

bool under_noexcept()
{
  return noexcept(([] { return 3; })());  // <- here
}
