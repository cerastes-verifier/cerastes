// expect: rejected cerastes-unsupported_expression @ L7
// twin: tests/scalar/mode_query_system_headers.cpp
// Pins: record 0020, question 1610: a name formed by a paste stands in no file and is read after macro expansion
#include <cerastes.h>

#define P(a, b) a##b
static_assert(P(__builtin_, constant_p)(3));  // <- here
int f() { return 0; }
