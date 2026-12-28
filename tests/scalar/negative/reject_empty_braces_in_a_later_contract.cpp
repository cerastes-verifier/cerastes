// expect: rejected cerastes-unsupported_expression @ L9
// twin: tests/scalar/empty_braces_that_hide_no_type.cpp
// verify-options: --stdlib=libc++
// Pins: record 0084 C7 (v) with question 2039: a later contract is judged as the first is. The front end holds the two equal (`sizeof` is 4 for both); g++ and clang++ read 8 in the later one, which the function does not satisfy; tied to libc++ because with libstdc++ the front end sees two different contracts there
#include <cerastes.h>
#include <string>
#include <type_traits>
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(int));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(std::conditional_t<(sizeof(std::string) == 24), int, long>{})) { return 4; }  // <- 1
