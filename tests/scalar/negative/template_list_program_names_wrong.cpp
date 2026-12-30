// expect: error postcondition @ L19
// expect: error postcondition @ L24
// expect: error postcondition @ L29
// expect: error postcondition @ L34
// mode: c++20; platform: linux
// twin: tests/scalar/template_list_program_names.cpp
// Pins: record 0084 C9 (ii): the accepted arguments are read with their own values; each function claims another.
#include <cerastes.h>
#include <limits>
#include <type_traits>
#include <vector>

struct K { int x; };
namespace app { struct value { int v; }; }


int of_a_class_named_k() CERASTES_ENSURES(r, r == 4)
{
  return (int)sizeof(std::add_pointer_t<std::vector<K>>);  // <- here
}

int of_an_own_value() CERASTES_ENSURES(r, r == 4)
{
  return (int)sizeof(std::add_pointer_t<std::vector<app::value>>);  // <- here
}

int of_numeric_limits() CERASTES_ENSURES(r, r == 4)
{
  return (int)sizeof(std::add_pointer_t<std::numeric_limits<int>>);  // <- here
}

int of_a_member_type_in_a_list() CERASTES_ENSURES(r, r == 8)
{
  return (int)sizeof(std::remove_const_t<std::vector<int>::value_type>);  // <- here
}
