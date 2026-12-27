// expect: rejected cerastes-unsupported_expression @ L16
// mode: c++20
// twin: tests/memory/const_stat_struct_static_assert.cpp
// Pins: M8 (record 0078 item 5): at namespace scope, a member of a structure whose pointer member names a variable that is defined later
// Shapes from the re-read's probes (audit-g3); tags and lines as the front end reports them
#include <cerastes.h>

extern int later;

struct config {
  int n;
  int *to;
};

static constexpr struct config K = {3, &later};
constexpr int N = K.n;  // <- here
int later = 5;

int main(void)
{
  return N - 3;
}
