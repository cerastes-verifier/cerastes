// expect: rejected cerastes-unsupported_expression @ L21
// mode: c++20
// twin: tests/memory/const_stat_struct_static_assert.cpp
// Pins: M8 (record 0078 item 5): at namespace scope, a member of a structure that holds a function pointer is not read before the functions exist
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
static_assert(T.n == 2);  // <- here

int main(void)
{
  return 0;
}
