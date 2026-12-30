// expect: rejected cerastes-unsupported_expression @ L22
// expect: rejected cerastes-unsupported_expression @ L27
// expect: rejected cerastes-unsupported_expression @ L33
// mode: c++20; platform: linux
// twin: tests/scalar/library_class_size_pair_libstdcxx.cpp
// Pins: record 0084 C9 (ii) (re-read RX, unsound once the size of a library class is read): a type computed from types, a static member function that reads as a function type and a trait's member type in the list of a `std::pair` are refused, so that no compiler's answer about a class reaches its size.
#include <cerastes.h>
#include <limits>
#include <memory>
#include <type_traits>
#include <utility>

struct S { const int c; };
typedef std::pair<short, char> first;
typedef std::pair<short, int> second;
typedef std::pair<short, unsigned long> third;
namespace app { struct epsilon { int x; }; }

// g++: 8, clang++ and the front end: 4
int of_a_computed_type() CERASTES_ENSURES(r, r == 4)
{
  return (int)sizeof(std::pair<short, std::common_type_t<std::is_trivial<S>, std::true_type, char>>);  // <- here
}

int of_a_member_function_read_as_a_type() CERASTES_ENSURES(r, r == 4)
{
  return (int)sizeof(std::pair<short, std::conditional_t<std::numeric_limits<std::is_trivial<S>>::epsilon(), char, int>>);  // <- here
}

// g++: 4, clang++ and the front end: 16
int of_a_trait_member() CERASTES_ENSURES(r, r == 16)
{
  return (int)sizeof(std::pair<short, std::conjunction<std::is_trivial<S>, std::alignment_of<long>>::value_type>);  // <- here
}
