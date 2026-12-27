// expect: frontend-error bad_attribute_template_substitution @ L9
// (The front end's error ends the run, so cerastes's own checks report nothing.)
// A lambda that depends on T only through decltype of a function parameter is not accepted.
// tag::bad[]
#include <cerastes.h>

template <class T>
bool all_pos([[maybe_unused]] T* data, [[maybe_unused]] int n)
  CERASTES_REQUIRES(cerastes::forall([](int i, decltype(data) a, int m) { return !(0 <= i && i < m) || a[i] > 0; }, data, n)) // <- error
{
  return true;
}

bool use(int* p)
{
  return all_pos(p, 1);
}
// end::bad[]
