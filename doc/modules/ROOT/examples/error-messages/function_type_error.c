// expect: error function-type:precondition @ L20
// mode: c23, c++20
// tag::source[]
#include <stddef.h>
#include <cerastes.h>

int half(int x)
    CERASTES_REQUIRES(0 <= x)
{
  return x / 2;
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
