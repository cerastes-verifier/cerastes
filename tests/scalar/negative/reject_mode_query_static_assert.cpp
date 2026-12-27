// expect: rejected cerastes-unsupported_expression @ L5
// twin: tests/scalar/mode_query_system_headers.cpp
// Pins: record 0020, question 1610: the name in ordinary code that no older rule refuses
#include <cerastes.h>
static_assert(__builtin_constant_p(3));  // <- here
int f() { return 0; }
