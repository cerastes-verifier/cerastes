// expect: error permission @ L21
// mode: c23, c++20
// &p[n] is one past the structures the function holds: passing it on is an error at the call, even to a function that takes the pointer but uses nothing behind it.
// tag::source[]
#include <cerastes.h>

struct point {
  int x;
  int y;
};

void ignore(struct point *)
{
}

void pass_past_end(struct point *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  (void)n;
  ignore(&p[n]);
}
// end::source[]
