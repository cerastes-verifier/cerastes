// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// Pins: record 0084 C9 (ii) (re-read RX, finding 3): a program's own `K` and `app::value` are arguments, though a library's header has a constant or a parameter of the name, as are `std::chrono::system_clock::time_point`, a member type of `std::map`, `std::numeric_limits<int>` and a listed member type in the list of an alias. The twins are negative/template_list_program_names_wrong.cpp and negative/template_list_computed_types.cpp.
#include <cerastes.h>
#include <chrono>
#include <limits>
#include <map>
#include <type_traits>
#include <vector>

struct K { int x; };
namespace app { struct value { int v; }; }

typedef std::vector<K> Keys;
typedef std::vector<app::value> Values;
typedef std::vector<std::chrono::system_clock::time_point> Times;
typedef std::map<int, long>::value_type Entry;

int of_a_class_named_k() CERASTES_ENSURES(r, r == 8)
{
  return (int)sizeof(std::add_pointer_t<std::vector<K>>);
}

int of_an_own_value() CERASTES_ENSURES(r, r == 8)
{
  return (int)sizeof(std::add_pointer_t<std::vector<app::value>>);
}

int of_numeric_limits() CERASTES_ENSURES(r, r == 8)
{
  return (int)sizeof(std::add_pointer_t<std::numeric_limits<int>>);
}

int of_a_member_type_in_a_list() CERASTES_ENSURES(r, r == 4)
{
  return (int)sizeof(std::remove_const_t<std::vector<int>::value_type>);
}
