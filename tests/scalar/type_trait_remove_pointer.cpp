// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0011 item 7 (questions 1042, 1603): the library's `std::remove_pointer_t` and `std::decay_t` stay accepted, though their definitions use the builtins; a builtin's name in a comment (__remove_pointer) or a string is none
#include <cerastes.h>
#include <type_traits>

int take(std::remove_pointer_t<int *> x, std::decay_t<const int &> y)
    CERASTES_REQUIRES(0 <= x && x < 100 && 0 <= y && y < 100)
    CERASTES_ENSURES(r, r == x + y)
{
  static_assert(true, "__remove_pointer in a string");
  std::remove_pointer_t<int *> z = x;
  return z + y;
}
