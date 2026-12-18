// expect: rejected cerastes-unsupported_type @ L9
// expect: frontend-warning declared_but_not_referenced @ L9
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: S15: a const array of bool is refused (the elements of a read-only block are integers or characters; the value rows have no bool cell text)
// Pre-registered from record 0075 item 11 (a) (D1) (Part C2), before any run: rejected cerastes-unsupported_type at the declaration
#include <cerastes.h>
#include <stddef.h>
static const bool B[2] = {true, false};  // <- here
