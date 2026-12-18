// expect: rejected cerastes-unsupported_declaration @ L10
// expect: frontend-warning declared_but_not_referenced @ L10
// mode: c23
// c-only: a const object without an initializer is an error in C++ (#257)
// twin: tests/memory/const_array_global_int.c
// Pins: S15: a const array without an initializer is refused (a read-only block is built from its list or string)
// Pre-registered from record 0075 item 11 (a) (Part C2), before any run: rejected cerastes-unsupported_declaration at the declaration
#include <cerastes.h>
#include <stddef.h>
static const int Z[3];  // <- here
