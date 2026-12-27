// expect: frontend-error bad_attribute_template_substitution @ L10
// (question 1604: the front end's error ends the run before cerastes's checks, so the second line is gone)
// expect: native-ok
// twin: tests/annotations/spec_functions/forall_function_template.cpp
// Mutation of the twin: the lambda's array parameter is declared decltype(data) instead of const T * (it depends on T only through decltype of a function parameter; handoff 5 item 2).
// Pins: record 0007 (J and the decltype limit): this form is rejected at the contract's line by the front end's bad_attribute_template_substitution since the merged fork (before, the substituted annotation held an error node and cerastes's own checks refused it)
#include <cerastes.h>

template <class T>
bool all_pos([[maybe_unused]] T* data, [[maybe_unused]] int n) CERASTES_REQUIRES(cerastes::forall([](int i, decltype(data) a, int m) { return !(0 <= i && i < m) || a[i] > 0; }, data, n))
{
  return true;
}

bool use(int* p)
{
  return all_pos(p, 1);
}
