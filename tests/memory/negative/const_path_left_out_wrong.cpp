// expect: error postcondition @ L15
// twin: tests/memory/const_path_left_out.cpp
// Pins: half B session b2 part 3 (d): the left-out part is zero, so another claim is reported
#include <cerastes.h>

struct In { int n; int m; };
struct R { In in; };

constexpr R T[3] = {{{1, 2}}, {{3, 4}}};

int of_a_left_out_element()
    CERASTES_ENSURES(r, r == 1)
{
  In t = T[2].in;
  return t.n;  // <- here
}
