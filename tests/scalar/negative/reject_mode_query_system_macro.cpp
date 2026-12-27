// expect: rejected cerastes-unsupported_expression @ L7
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/mode_query_system_headers.cpp
// Pins: record 0020, question 1610: a name that a system header's macro supplies at a position of a verified file is the file's
#include <cerastes.h>
#include <sysfix_mode_query.h>
static_assert(SYSFIX_MODE_OF(3));  // <- here
int f() { return 0; }
