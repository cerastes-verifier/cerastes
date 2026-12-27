// expect: rejected cerastes-unsupported_expression @ L15
// mode: c++20
// twin: tests/memory/const_stat_struct_static_assert.cpp
// Pins: M8 (record 0078 item 5): a member of a `constexpr` structure as the bound of an array member
// Shapes from the re-read's probes (audit-g3); tags and lines as the front end reports them
#include <cerastes.h>

struct config {
  int n;
};

static constexpr struct config K = {2};

struct table {
  int a[K.n];  // <- here
};

int main(void)
{
  table t = {{1, 2}};
  return t.a[1] - 2;
}
