// expect: rejected cerastes-unsupported_type @ L12
// expect: frontend-warning declared_but_not_referenced @ L12
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: S15: a const array of structures is refused
// Pre-registered from record 0075 item 11 (a) (Part C2), before any run: rejected cerastes-unsupported_type at the declaration
#include <cerastes.h>
#include <stddef.h>
struct P {
  int a;
};
static const struct P Q[2] = {{1}, {2}};  // <- here
