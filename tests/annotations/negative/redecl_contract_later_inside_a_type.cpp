// expect: rejected cerastes-unsupported_expression @ L21
// expect: rejected cerastes-unsupported_expression @ L24
// expect: rejected cerastes-unsupported_expression @ L27
// expect: rejected cerastes-unsupported_expression @ L30
// twin: tests/annotations/contracts/redecl_written_same.c
// Pins: record 0006 item 6 with question 2039: a later contract that names the library is refused where the name stands inside a type too: in a function type's parameter (re-read Y: accepted, with both libraries), as the class member's type of a pointer to member, and in an array's bound.
// The front end and g++ 16 read 4 in rows 1, 3 and 4 (`decltype(hh(int{}, 1))` is `int` for them) and clang++ 21 reads 1 (`char`, the other overload), so for a clang++ build the function does not satisfy them. Row 2's size is 8 in every build: only the refusal fails the test
#include <cerastes.h>
#include <type_traits>
int hh(char*, int);
char hh(long, long);
int pk(int (*)(int));
char pk(int (*)(char));
struct S { int m; };
using CI = int;
using CC = char;
int pick(int (*p)(CI));
char pick(int (*p)(CC));

int of_a_parameter_of_a_function_pointer(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(pk((int (*)(std::remove_const<int>::type))0))));
int of_a_parameter_of_a_function_pointer(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(pk((int (*)(std::remove_const<decltype(hh(int{}, 1))>::type))0)))) { return 4; }  // <- 1

int of_a_pointer_to_member(int n) CERASTES_ENSURES(r, r == (int)sizeof(std::remove_const<int>::type S::*));
int of_a_pointer_to_member(int n) CERASTES_ENSURES(r, r == (int)sizeof(std::remove_const<decltype(hh(int{}, 1))>::type S::*)) { return 8; }  // <- 2

int of_a_parameter_under_a_call_picked_by_an_alias(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(pick((int (*)(std::remove_const<int>::type))nullptr))));
int of_a_parameter_under_a_call_picked_by_an_alias(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(pick((int (*)(std::remove_const<decltype(hh(int{}, 1))>::type))nullptr)))) { return 4; }  // <- 3

int of_an_array_bound(int n) CERASTES_ENSURES(r, r == (int)sizeof(char[sizeof(std::remove_const<int>::type)]));
int of_an_array_bound(int n) CERASTES_ENSURES(r, r == (int)sizeof(char[sizeof(std::remove_const<decltype(hh(int{}, 1))>::type)])) { return 4; }  // <- 4
