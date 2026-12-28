// expect: rejected cerastes-unsupported_expression @ L18
// expect: rejected cerastes-unsupported_expression @ L25
// twin: tests/memory/null_path_written_list.cpp
// Pins: refused although right (fail closed; re-read E4, should-fix 2): a copy of a part that the list leaves out, itself or with what stands around it. Each
// claim is the compilers' value, so only the refusal fails the test
#include <cerastes.h>

struct In { int n; int m; };
struct R { In in; };
struct H { In it[2]; };

constexpr R T[3] = {{{1, 2}}, {{3, 4}}};
constexpr H h = {};

int of_a_left_out_element()
    CERASTES_ENSURES(r, r == 0)
{
  In t = T[2].in;  // <- here
  return t.n;
}

int of_a_left_out_member()
    CERASTES_ENSURES(r, r == 0)
{
  In t = h.it[1];  // <- here
  return t.n;
}
