// expect: frontend-error bad_attribute_template_substitution @ L9
// expect: native-ok
// twin: tests/annotations/spec_functions/forall_function_template.cpp
// Mutation of the twin: the lambda's parameter is declared decltype(n) of a plain int function parameter (not dependent) and is unused in the body; the substitution of its type fails.
// Pins: record 0007 (J): the front end's one error at the contract's line (before the merged fork it reported nothing and cerastes's check of the lambda's parameter types, now a second net, refused it)
#include <cerastes.h>

template <class T>
bool all_pos([[maybe_unused]] T* data, [[maybe_unused]] int n) CERASTES_REQUIRES(cerastes::forall([](int i, decltype(n) m) { return i >= 0; }, n))
{
  return true;
}

bool use(int* p)
{
  return all_pos(p, 1);
}
