// expect: rejected cerastes-call_in_annotation @ L25
// expect: rejected cerastes-unsupported_expression @ L25
// mode: c++20
// twin: tests/memory/const_stat_struct_fn_value_constexpr.cpp
// Pins: M8 (record 0076 item 4): a `pure` body over a function pointer member of a `constexpr` structure (two rows at the line: the structure's callback counts as a named function, and the body names a read-only block)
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

CERASTES_PURE int same(int x)
{
  return T.f != nullptr ? x : 0;  // <- here
}

int main(void)
{
  return 0;
}
