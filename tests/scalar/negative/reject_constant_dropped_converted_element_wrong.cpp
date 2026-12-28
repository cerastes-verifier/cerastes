// expect: rejected cerastes-unsupported_expression @ L11
// twin: tests/scalar/constant_front_end_made_values.cpp
// Pins: record 0020, question 1614: an array element of another type than its computed value: the front end keeps nothing of what was written there, and the constant is refused (its own file: it is not reported beside the units of reject_constant_dropped_converted_wrong.cpp)
#include <string_view>
#include <cerastes.h>

// g++ 16, clang 21 and libc++ compute 1; the front end computed 2 before the fix of EDG bug 0036
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)

// no `switch`: an element of another type than its value; the compilers return 1
[[maybe_unused]] constexpr long converted_element[1] = {DIFF % 2};  // <- here
long element_of_a_long_array()
    CERASTES_ENSURES(r, r == 0)
{
  return converted_element[0];
}
