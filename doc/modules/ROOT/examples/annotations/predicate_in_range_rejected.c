// expect: rejected cerastes-predicate @ L7
// mode: c23, c++20
// A predicate over values is not read by cerastes verify yet (home: M8, question 576): it is rejected at its declaration.
// tag::predicate[]
#include <cerastes.h>

CERASTES_PREDICATE bool in_range(int lo, int hi, int v)
{
  return lo <= v && v < hi;
}

int use(int lo, int hi, int v)
    CERASTES_REQUIRES(in_range(lo, hi, v))
{
  (void)lo;
  (void)hi;
  return v;
}
// end::predicate[]
