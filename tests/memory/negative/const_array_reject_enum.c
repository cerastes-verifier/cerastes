// expect: rejected cerastes-unsupported_type @ L10
// expect: frontend-warning declared_but_not_referenced @ L10
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: S15: a const array of an enumeration is refused (elements are integers or characters)
// Pre-registered from record 0075 item 11 (a) (D1) (Part C2), before any run: rejected cerastes-unsupported_type at the declaration
#include <cerastes.h>
#include <stddef.h>
enum E { X, Y };
static const enum E T[2] = {X, Y};  // <- here
