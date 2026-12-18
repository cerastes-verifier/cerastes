// expect: rejected cerastes-unsupported_declaration @ L10
// expect: rejected cerastes-unsupported_type @ L11
// expect: frontend-warning declared_but_not_referenced @ L11
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: S15: a const array reached through a typedef (write the array declarator) is refused; the typedef itself is the const array type
// Pre-registered from record 0075 item 11 (a) (Part C2), before any run: rejected at the typedef (unsupported_declaration) and at the variable (unsupported_type), as the frozen C1 refuses them
#include <cerastes.h>
#include <stddef.h>
typedef const int T3[3];  // <- here
static T3 K = {1, 2, 3};  // <- here
