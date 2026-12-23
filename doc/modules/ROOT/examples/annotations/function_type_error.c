// expect: error function-type:precondition @ L20
// mode: c23, c++20
// A function that asks for more than its type grants: a call through the pointer could pass it 0.
// tag::source[]
#include <cerastes.h>

typedef bool keep_if(int x)
    CERASTES_REQUIRES(x >= 0)
    CERASTES_ENSURES(r, !r || x > 0);

bool is_small(int x)
    CERASTES_REQUIRES(x > 0)
    CERASTES_ENSURES(r, r == (x < 10))
{
  return x < 10;
}

int main(void)
{
  keep_if *keep = is_small;
  return keep(0);
}
// end::source[]
