// expect: verified
// expect: native-ok
// mode: c23, c++20
// A contract on a function type: a call through a pointer of the type, and a function converted to it.
// tag::type[]
#include <cerastes.h>
#include <stddef.h>

typedef bool keep_if(int x)
    CERASTES_REQUIRES(x >= 0)
    CERASTES_ENSURES(r, !r || x > 0);
// end::type[]

// tag::call[]
int share(keep_if *keep, int n)
    CERASTES_REQUIRES(keep != NULL && n >= 0)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (keep(i)) {
      return 100 / i;
    }
    ++i;
  }
  return 0;
}
// end::call[]

// tag::convert[]
bool is_lucky(int x)
    CERASTES_REQUIRES(x >= 0)
    CERASTES_ENSURES(r, r == (x == 7))
{
  return x == 7;
}

int main(void)
{
  return share(is_lucky, 10);
}
// end::convert[]
