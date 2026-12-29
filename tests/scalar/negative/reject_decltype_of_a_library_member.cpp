// expect: rejected cerastes-unsupported_expression @ L16
// expect: rejected cerastes-unsupported_expression @ L17
// twin: tests/scalar/sizeof_operand_types.cpp
// Pins: record 0084 C7 (i), no name of the library's under `decltype`: the value of a library trait (`::value`) in the operand is refused. C7 (i) refuses these two lines whatever attribute the functions have: without `noreturn` they are refused the same
// way, and this test does not hold anything about `noreturn`. The program is the one in which the refusal matters: clang keeps the GNU attribute `noreturn` in a function's type, the front end and GCC do not, so clang++ picks `pk(unsigned long)` and reads
// past the array. The same split through a library's member type is not refused by this rule (question 2042, the C++ library row)
#include <cerastes.h>
#include <type_traits>

__attribute__((noreturn)) void stops(int);
void returns(int);

int pk(int) CERASTES_ENSURES(r, r == 0) { return 0; }
int pk(unsigned long) CERASTES_ENSURES(r, r == 1) { return 1; }

typedef decltype(std::disjunction<std::is_same<decltype(&stops), void (*)(int)>, std::alignment_of<char>>::value + 0) Against_a_written_type;  // <- 1
typedef decltype(std::disjunction<std::is_same<decltype(&stops), decltype(&returns)>, std::alignment_of<char>>::value + 0) Against_another_function;  // <- 2

int against_a_written_type() CERASTES_ENSURES(r, r == 5) { char a[1] = {5}; Against_a_written_type t = 0; return a[pk(t)]; }
int against_another_function() CERASTES_ENSURES(r, r == 5) { char a[1] = {5}; Against_another_function t = 0; return a[pk(t)]; }
