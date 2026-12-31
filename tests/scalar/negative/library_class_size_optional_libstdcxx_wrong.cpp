// expect: error postcondition @ L31
// expect: error postcondition @ L35
// expect: error postcondition @ L39
// expect: error postcondition @ L46
// expect: error postcondition @ L51
// expect: error postcondition @ L55
// expect: error postcondition @ L59
// expect: error postcondition @ L63
// expect: error postcondition @ L67
// expect: error postcondition @ L71
// mode: c++20; platform: linux
// twin: tests/scalar/library_class_size_optional_libstdcxx.cpp
// verify-options: --stdlib=libstdc++
// Pins: record 0083 item 7 (f): the sizes of the positive are the ones claimed there and no others: each function claims the number that another reader of the layout would give, the bound's one writes into the last byte and claims another value.
#include <cerastes.h>
#include <algorithm>
#include <functional>
#include <list>
#include <memory>
#include <optional>
#include <tuple>
#include <utility>
#include <variant>
#include <vector>

struct Later;
using Nested = std::ranges::in_found_result<std::ranges::in_found_result<int>>;

int an_optional_of_an_optional()
    CERASTES_ENSURES(r, r == 4)
{ return (int)sizeof(std::optional<std::optional<char>>); }  // <- here

int an_optional_of_a_variant()
    CERASTES_ENSURES(r, r == 4)
{ return (int)sizeof(std::optional<std::variant<char>>); }  // <- here

int an_optional_of_a_pair()
    CERASTES_ENSURES(r, r == 5)
{ return (int)sizeof(std::optional<std::pair<std::optional<char>, char>>); }  // <- here

int in_an_array_bound()
    CERASTES_ENSURES(r, r == 0)
{
    char a[sizeof(std::optional<std::optional<char>>)] = {};
    a[2] = 7;
    return a[2];  // <- here
}

int one_empty()
    CERASTES_ENSURES(r, r == 0)
{ return (int)sizeof(std::tuple<std::less<int>>); }  // <- here

int one_empty_and_a_value()
    CERASTES_ENSURES(r, r == 8)
{ return (int)sizeof(std::tuple<std::less<int>, int>); }  // <- here

int a_pair_of_two_empties()
    CERASTES_ENSURES(r, r == 1)
{ return (int)sizeof(std::pair<std::less<int>, std::greater<int>>); }  // <- here

int a_list_node()
    CERASTES_ENSURES(r, r == 32)
{ return (int)sizeof(std::_List_node<int>); }  // <- here

int an_argument_of_a_program_not_complete()
    CERASTES_ENSURES(r, r == 16)
{ return (int)(sizeof(std::unique_ptr<Later>) + sizeof(std::shared_ptr<Later>)); }  // <- here

int an_argument_of_no_size_taken()
    CERASTES_ENSURES(r, r == 32)
{ return (int)sizeof(std::vector<Nested>); }  // <- here
