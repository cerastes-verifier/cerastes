// expect: rejected cerastes-unsupported_expression @ L16
// twin: tests/memory/null_path_written_list.cpp
// Pins: refused although right (fail closed; re-read E4, should-fix 2): an element's address read through a member (`A[0].u`, which holds `&g`): an element's
// address has its own readers, which take `.` steps alone. The claim is the compilers' value, so only the refusal fails the test
#include <cerastes.h>

static int g = 0;

struct U { int* u; int n; };

constexpr U A[1] = {{&g, 1}};

int of_an_elements_address()
    CERASTES_ENSURES(r, r == 1)
{
  int* p = A[0].u;  // <- here
  return p == &g;
}
