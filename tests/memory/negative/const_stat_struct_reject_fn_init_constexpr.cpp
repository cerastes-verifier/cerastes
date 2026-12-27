// expect: rejected cerastes-unsupported_expression @ L23
// expect: rejected cerastes-unsupported_expression @ L27
// mode: c++20
// twin: tests/memory/const_stat_struct_fn_value_constexpr.cpp
// Pins: M8 (record 0076 item 4): a function pointer member of a `constexpr` structure as the initializer of a `static` local or of a global function pointer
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

unop global_one = T.f;  // <- here

int local_one(void)
{
  static unop s = T.f;  // <- here
  return s(T.n);
}

int main(void)
{
  return 0;
}
