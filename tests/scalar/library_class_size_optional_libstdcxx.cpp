// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// Pins: record 0083 item 7 (f): what libstdc++ lays out one way is accepted: `optional` around `optional`, `variant` and a pair of them, a tuple of one empty class and a value, a pair of two empty classes, the node of a list of `int`, a type argument that is not complete (a program's own, or a result nested in itself that no size was taken of).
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
    CERASTES_ENSURES(r, r == 3)
{
    return (int)sizeof(std::optional<std::optional<char>>);
}

int an_optional_of_a_variant()
    CERASTES_ENSURES(r, r == 3)
{
    return (int)sizeof(std::optional<std::variant<char>>);
}

int an_optional_of_a_pair()
    CERASTES_ENSURES(r, r == 4)
{
    return (int)sizeof(std::optional<std::pair<std::optional<char>, char>>);
}

int in_an_array_bound()
    CERASTES_ENSURES(r, r == 7)
{
    char a[sizeof(std::optional<std::optional<char>>)] = {};
    a[2] = 7;
    return a[2];
}

int one_empty()
    CERASTES_ENSURES(r, r == 1)
{
    return (int)sizeof(std::tuple<std::less<int>>);
}

int one_empty_and_a_value()
    CERASTES_ENSURES(r, r == 4)
{
    return (int)sizeof(std::tuple<std::less<int>, int>);
}

int a_pair_of_two_empties()
    CERASTES_ENSURES(r, r == 2)
{
    return (int)sizeof(std::pair<std::less<int>, std::greater<int>>);
}

int a_list_node()
    CERASTES_ENSURES(r, r == 24)
{
    return (int)sizeof(std::_List_node<int>);
}

int an_argument_of_a_program_not_complete()
    CERASTES_ENSURES(r, r == 24)
{
    return (int)(sizeof(std::unique_ptr<Later>) + sizeof(std::shared_ptr<Later>));
}

int an_argument_of_no_size_taken()
    CERASTES_ENSURES(r, r == 24)
{
    return (int)sizeof(std::vector<Nested>);
}
