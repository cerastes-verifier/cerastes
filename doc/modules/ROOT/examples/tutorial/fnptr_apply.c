// expect: verified
// expect: native-ok
// mode: c23, c++20
// A contract on a function type: a function that calls a pointer of that type, and two functions that are passed to it.
// tag::type[]
#include <cerastes.h>
#include <stddef.h>

typedef int step_fn(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(r, 0 <= r && r <= 1000);
// end::type[]

// tag::apply[]
int apply_twice(step_fn *f, int x)
    CERASTES_REQUIRES(f != NULL && 0 <= x && x < 1000)
    CERASTES_ENSURES(r, 0 <= r && r <= 1000)
{
  int y = f(x);
  if (y == 1000) {
    // The type does not take 1000 as an argument.
    return y;
  }
  return f(y);
}
// end::apply[]

// tag::caller[]
int add_one(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(r, r == x + 1)
{
  return x + 1;
}

// Asks for less than the type grants and promises more than the type does: both are allowed.
int halve(int x)
    CERASTES_REQUIRES(x >= 0)
    CERASTES_ENSURES(r, r == x / 2)
{
  return x / 2;
}

int main(void)
{
  int a = apply_twice(add_one, 40);
  int b = apply_twice(halve, 40);
  return a < b;
}
// end::caller[]
