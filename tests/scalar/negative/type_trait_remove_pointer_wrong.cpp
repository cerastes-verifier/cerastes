// expect: error postcondition @ L13
// mode: c++20
// twin: tests/scalar/type_trait_remove_pointer.cpp
// Pins: the twin of type_trait_remove_pointer.cpp: the result is off by one
#include <cerastes.h>
#include <type_traits>

int take(std::remove_pointer_t<int *> x, std::decay_t<const int &> y)
    CERASTES_REQUIRES(0 <= x && x < 100 && 0 <= y && y < 100)
    CERASTES_ENSURES(r, r == x + y)
{
  std::remove_pointer_t<int *> z = x;
  return z + y + 1;
}
