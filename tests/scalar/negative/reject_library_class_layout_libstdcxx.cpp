// expect: rejected cerastes-unsupported_expression @ L24
// expect: rejected cerastes-unsupported_expression @ L28
// expect: rejected cerastes-unsupported_expression @ L32
// expect: rejected cerastes-unsupported_expression @ L36
// expect: rejected cerastes-unsupported_expression @ L40
// expect: rejected cerastes-unsupported_expression @ L44
// expect: rejected cerastes-unsupported_expression @ L48
// expect: rejected cerastes-unsupported_expression @ L52
// expect: rejected cerastes-unsupported_expression @ L56
// expect: rejected cerastes-unsupported_expression @ L61
// expect: rejected cerastes-unsupported_expression @ L69
// mode: c++20; platform: linux
// twin: tests/scalar/library_class_size_layout.cpp
// verify-options: --stdlib=libstdc++
// Pins: record 0083 item 7 (f): `std::ranges::in_found_result<I>` is `{ [[no_unique_address]] I in; bool found; }`: g++ puts `found` of an outer one into the tail padding of an inner one and clang does not, so that no number of the front end's holds for both. One function for each row of scripts/stdlib_values.txt that is marked `differ` with this test, its type spelled as the row spells it; and the write behind an array that such a number would allow.
#include <cerastes.h>
#include <algorithm>
#include <ranges>

using Both = std::ranges::in_in_result<int*, int*>;

int nested()
    CERASTES_ENSURES(r, r == 0)
{ return (int)sizeof(std::ranges::in_found_result<std::ranges::in_found_result<int*>>); }  // <- here

int a_value_of_a_function()
    CERASTES_ENSURES(r, r == 0)
{ return (int)sizeof(std::ranges::in_fun_result<std::ranges::in_fun_result<int*, char>, char>); }  // <- here

int two_inputs()
    CERASTES_ENSURES(r, r == 0)
{ return (int)sizeof(std::ranges::in_in_result<std::ranges::in_in_result<int*, char>, char>); }  // <- here

int input_and_output()
    CERASTES_ENSURES(r, r == 0)
{ return (int)sizeof(std::ranges::in_out_result<std::ranges::in_out_result<int*, char>, char>); }  // <- here

int two_inputs_and_an_output()
    CERASTES_ENSURES(r, r == 0)
{ return (int)sizeof(std::ranges::in_in_out_result<std::ranges::in_in_out_result<int*, int*, char>, char, char>); }  // <- here

int an_input_and_two_outputs()
    CERASTES_ENSURES(r, r == 0)
{ return (int)sizeof(std::ranges::in_out_out_result<std::ranges::in_out_out_result<int*, int*, char>, char, char>); }  // <- here

int a_result_in_another()
    CERASTES_ENSURES(r, r == 0)
{ return (int)sizeof(std::ranges::in_out_result<std::ranges::in_found_result<int*>, char>); }  // <- here

int inside_a_view()
    CERASTES_ENSURES(r, r == 0)
{ return (int)sizeof(std::ranges::in_found_result<std::ranges::single_view<std::ranges::in_found_result<int*>>>); }  // <- here

int inside_two_views()
    CERASTES_ENSURES(r, r == 0)
{ return (int)sizeof(std::ranges::in_found_result<std::ranges::single_view<std::ranges::single_view<std::ranges::in_found_result<int*>>>>); }  // <- here

int write_behind()
    CERASTES_ENSURES(r, r == 7)
{
    char a[sizeof(std::ranges::in_out_result<std::ranges::in_found_result<int*>, char>)] = {};  // <- here
    a[23] = 7;
    return a[23];
}

int three_deep()
    CERASTES_ENSURES(r, r == 32)
{
    return (int)sizeof(std::ranges::in_found_result<std::ranges::in_found_result<Both>>);  // <- here
}
