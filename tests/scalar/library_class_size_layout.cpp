// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// Pins: record 0083 item 7 (f): a class of the library whose size GCC and Clang agree on is accepted: a result of an algorithm, the owning pointers, `std::tuple` and `std::optional`; a `[[no_unique_address]]` member of a class that has no tail padding, and one of an empty class. The file runs under both libraries.
#include <cerastes.h>
#include <algorithm>
#include <memory>
#include <optional>
#include <tuple>
#include <utility>

using Found = std::ranges::in_found_result<int*>;
using Both = std::ranges::in_in_result<int*, int*>;

int one_result()
    CERASTES_ENSURES(r, r == 16)
{
    return (int)sizeof(Found);
}

int alignment()
    CERASTES_ENSURES(r, r == 8)
{
    return (int)alignof(Found);
}

int in_an_array_bound()
    CERASTES_ENSURES(r, r == 7)
{
    char a[sizeof(Found)] = {};
    a[15] = 7;
    return a[15];
}

int an_owner()
    CERASTES_ENSURES(r, r == 8)
{
    return (int)sizeof(std::unique_ptr<int>);
}

int a_shared_owner()
    CERASTES_ENSURES(r, r == 16)
{
    return (int)sizeof(std::shared_ptr<int>);
}

int two_members()
    CERASTES_ENSURES(r, r == 8)
{
    return (int)sizeof(std::tuple<int, char>);
}

int maybe_one()
    CERASTES_ENSURES(r, r == 8)
{
    return (int)sizeof(std::optional<int>);
}

// `Both` has no tail padding, so that the `[[no_unique_address]]` member of this type lays it out one way
int no_tail_padding()
    CERASTES_ENSURES(r, r == 24)
{
    return (int)sizeof(std::ranges::in_found_result<Both>);
}

int an_empty_member()
    CERASTES_ENSURES(r, r == 1)
{
    return (int)sizeof(std::ranges::in_found_result<std::piecewise_construct_t>);
}

int an_empty_member_beside_another()
    CERASTES_ENSURES(r, r == 4)
{
    return (int)sizeof(std::ranges::in_out_result<std::piecewise_construct_t, int>);
}
