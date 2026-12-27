// expect: rejected cerastes-unsupported_expression @ L6
// verify-options: -DASK=__builtin_constant_p
// twin: tests/scalar/mode_query_system_headers.cpp
// Pins: record 0020, question 1610: a name given on the command line stands in no file and is read after macro expansion
#include <cerastes.h>
static_assert(ASK(3));  // <- here
int f() { return 0; }
