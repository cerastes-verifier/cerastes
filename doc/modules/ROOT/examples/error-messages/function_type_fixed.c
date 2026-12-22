// expect: verified
// expect: native-ok
// mode: c23, c++20
// The same program, fixed: the function asks nothing that the pointer's type does not give.
// tag::source[]
#include <stddef.h>
#include <cerastes.h>

int half(int x)
{
  return x < 0 ? 0 : x / 2;
}

int apply(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  return f(x);
}

int use(int x) {
  return apply(half, x);
}
// end::source[]
