// expect: rejected cerastes-unsupported_expression @ tests/scalar/headers/lambda_unevaluated.h:L2
// twin: tests/scalar/array_bound_constant_unevaluated.cpp
// Pins: record 0020, question 1608: a user header is verified with the file, and its lambda is refused there
#include <cerastes.h>
#include "../headers/lambda_unevaluated.h"

int f() { return 0; }
