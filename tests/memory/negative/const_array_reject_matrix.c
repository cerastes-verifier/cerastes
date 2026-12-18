// expect: rejected cerastes-unsupported_type @ L9
// expect: frontend-warning declared_but_not_referenced @ L9
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: S15, ruling 352: a const array of arrays (a matrix) is refused
// Pre-registered from record 0075 item 11 (a) (Part C2), before any run: rejected cerastes-unsupported_type at the declaration
#include <cerastes.h>
#include <stddef.h>
static const int M[2][2] = {{1, 2}, {3, 4}};  // <- here
