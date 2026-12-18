// expect: rejected cerastes-unsupported_type @ L9
// expect: frontend-warning declared_but_not_referenced @ L9
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: S15: a const array of pointers (const char *const names[2]: its elements would be addresses) is refused
// Pre-registered from record 0075 item 11 (a) (Part C2), before any run: rejected cerastes-unsupported_type at the declaration
#include <cerastes.h>
#include <stddef.h>
static const char *const names[2] = {"a", "b"};  // <- here
