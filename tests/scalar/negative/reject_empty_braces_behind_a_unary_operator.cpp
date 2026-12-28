// expect: rejected cerastes-unsupported_expression @ L12
// expect: rejected cerastes-unsupported_expression @ L13
// expect: rejected cerastes-unsupported_expression @ L14
// expect: rejected cerastes-unsupported_expression @ L15
// twin: tests/scalar/empty_braces_that_hide_no_type.cpp
// Pins: record 0084 C7 (v), a unary operator written without parentheses, or `return`, in front of the type is no declaration word. The comment inside the braces keeps the type from the check at the constant's place. The front end takes `int` (size 4), as each function
// claims; g++ and clang++ take `long` (8). `__datasizeof` is clang's alone (GCC has no such operator). Behind `return` the zero has the same value for every reader: that row is refused though harmless
#include <cerastes.h>
#include <string>
#include <type_traits>

int behind_sizeof() CERASTES_ENSURES(r, r == 4) { return (int)(sizeof std::conditional_t<(sizeof(std::string) == 24), int, long>{/**/}); }  // <- 1
int behind_alignof_of_gnu() CERASTES_ENSURES(r, r == 4) { return (int)(__alignof__ std::conditional_t<(sizeof(std::string) == 24), int, long>{/**/}); }  // <- 2
int behind_datasizeof() CERASTES_ENSURES(r, r == 4) { return (int)(__datasizeof std::conditional_t<(sizeof(std::string) == 24), int, long>{/**/}); }  // <- 3
int behind_return() CERASTES_ENSURES(r, r == 0) { return std::conditional_t<(sizeof(std::string) == 24), int, long>{/**/}; }  // <- 4
