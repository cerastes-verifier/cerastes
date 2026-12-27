// expect: error postcondition @ L15
// twin: tests/scalar/statement_expression_braced_lists.cpp
// Pins: record 0020, question 1611: the twin: the braced lists are read, not passed over
#include <cerastes.h>

struct Pair { int first; int second; };

int sum(Pair p)
    CERASTES_REQUIRES(0 <= p.first && p.first < 100 && 0 <= p.second && p.second < 100)
    CERASTES_ENSURES(r, r == p.first + p.second);

int as_an_argument()
    CERASTES_ENSURES(r, r == 4)
{
  return sum({1, 2});
}
