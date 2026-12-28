// expect: verified
// expect: native-ok
// Pins: half B session b2 part 3 (d): a copy of a part that a list leaves out, itself or with what stands around it, of a `constexpr` object is accepted, with the compilers' value. The twin:
// negative/const_path_left_out_wrong.cpp
#include <cerastes.h>

struct In { int n; int m; };
struct R { In in; };
struct H { In it[2]; };

constexpr R T[3] = {{{1, 2}}, {{3, 4}}};
constexpr H h = {};

int of_a_left_out_element()
    CERASTES_ENSURES(r, r == 0)
{
  In t = T[2].in;
  return t.n;
}

int of_a_left_out_member()
    CERASTES_ENSURES(r, r == 0)
{
  In t = h.it[1];
  return t.n;
}
