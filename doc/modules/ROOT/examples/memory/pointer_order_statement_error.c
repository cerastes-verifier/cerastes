// expect: error check @ L14
// mode: c23, c++20
// In an annotation an ordering is a statement: "both in one object, p before q". Over two different arrays it is false, so `!(p < q)` holds and `q <= p` does not.
// tag::source[]
#include <cerastes.h>

int order(void)
{
  int a[2] = {0, 0};
  int b[2] = {0, 0};
  int *p = a;
  int *q = b;
  CERASTES_CHECK(!(p < q));
  CERASTES_CHECK(q <= p);
  return *p + *q;
}
// end::source[]
