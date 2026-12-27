// expect: rejected cerastes-unsupported_expression @ L24
// expect: rejected cerastes-unsupported_expression @ L30
// mode: c++20
// twin: tests/memory/const_stat_struct_fn_value_constexpr.cpp
// Pins: M8 (record 0076 item 4): a contract over a function pointer member of a `constexpr` structure, which the front end folds to the function (a `requires`, an `ensures`)
// Shapes from the re-read's probes (audit-g3); tags and lines as the front end reports them
#include <cerastes.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < 100 ? x + 1 : x;
}

struct ops {
  unop f;
  int n;
};

static constexpr struct ops T = {inc, 2};

int takes(unop p)
    CERASTES_REQUIRES(p == T.f)  // <- here
{
  return p(T.n);
}

int gives(void)
    CERASTES_ENSURES(r, T.f == inc)  // <- here
{
  return 0;
}

int main(void)
{
  return 0;
}
