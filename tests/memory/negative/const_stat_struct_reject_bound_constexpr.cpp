// expect: rejected cerastes-unsupported_expression @ L15
// expect: rejected cerastes-unsupported_expression @ L21
// mode: c++20
// twin: tests/memory/const_stat_struct_constexpr.cpp
// Pins: a member of a `constexpr` structure of static storage as an array bound, at namespace scope and in a function, is refused. Fail closed (question 1530): the program is correct, and the closed list of bounds in C++ (record 0020's amendment) has literals, enumerators and named constants, not a structure's member
#include <cerastes.h>

struct point {
  int x;
  int y;
};

constexpr struct point P = {3, 4};

int sizes[P.y];  // <- here

int main(void)
    CERASTES_ENSURES(r, r == 0)
{
  sizes[3] = 0;
  int local[P.x] = {0, 0, 0};  // <- here
  return local[2] + sizes[3];
}
