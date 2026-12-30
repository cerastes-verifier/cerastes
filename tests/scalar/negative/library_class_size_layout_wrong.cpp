// expect: error postcondition @ L19
// expect: error postcondition @ L25
// expect: error postcondition @ L32
// expect: error postcondition @ L38
// expect: error postcondition @ L44
// expect: error postcondition @ L50
// expect: error postcondition @ L56
// expect: error postcondition @ L62
// mode: c++20; platform: linux
// twin: tests/scalar/library_class_size_layout.cpp
// Pins: record 0083 item 7 (f): the sizes of the positive are the ones claimed there and no others: each function claims another number, the bound's one writes behind the array.
#include <cerastes.h>
#include <algorithm>
#include <memory>
#include <optional>
#include <tuple>
#include <utility>

int one_result() CERASTES_ENSURES(r, r == 12) { return (int)sizeof(std::ranges::in_found_result<int*>); }  // <- here
using Found = std::ranges::in_found_result<int*>;
using Both = std::ranges::in_in_result<int*, int*>;

int alignment()
    CERASTES_ENSURES(r, r == 4)
{ return (int)alignof(Found); }  // <- here

int in_an_array_bound()
    CERASTES_ENSURES(r, r == 7)
{
    char a[sizeof(Found)] = {};
    a[15] = 7;
    return (int)sizeof(a) + a[0];  // <- here
}

int an_owner()
    CERASTES_ENSURES(r, r == 16)
{
    return (int)sizeof(std::unique_ptr<int>);  // <- here
}

int a_shared_owner()
    CERASTES_ENSURES(r, r == 8)
{
    return (int)sizeof(std::shared_ptr<int>);  // <- here
}

int two_members()
    CERASTES_ENSURES(r, r == 5)
{
    return (int)sizeof(std::tuple<int, char>);  // <- here
}

int maybe_one()
    CERASTES_ENSURES(r, r == 4)
{
    return (int)sizeof(std::optional<int>);  // <- here
}

int no_tail_padding()
    CERASTES_ENSURES(r, r == 17)
{
    return (int)sizeof(std::ranges::in_found_result<Both>);  // <- here
}
