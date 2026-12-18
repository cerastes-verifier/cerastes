// expect: rejected cerastes-unsupported_type @ L9
// mode: c23
// c-only: _Atomic is a keyword in C only
// twin: tests/memory/const_array_global_int.c
// Pins: M8: a const _Atomic element type is refused by the _Atomic row (row 0, before the const rows)
// Pre-registered from record 0075 item 11 (a) (Part C2), before any run: rejected cerastes-unsupported_type at the declaration
#include <cerastes.h>
#include <stddef.h>
const _Atomic int A[2] = {1, 2};  // <- here
