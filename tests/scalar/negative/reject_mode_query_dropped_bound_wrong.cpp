// expect: rejected cerastes-unsupported_expression @ L15
// expect: frontend-warning is_constant_evaluated_in_nonconstexpr_context @ L14
// twin: tests/scalar/mode_query_system_headers.cpp
// Pins: record 0020, question 1610: the front end used to drop this bound whole; it keeps it now (EDG bug 0035), and the array-bound rule refuses it:
// `f(1)` returns 2 with g++ 16 at -O0 and -O2 against `r == 1`, and 1 with clang 21
#include <string_view>
#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(((int (*)[({ int q = 3;  // <- here
    if (!__builtin_is_constant_evaluated()) n++;  // <- here
    for (int i = 0; i < 10; ++i) {} q; }) + (int)std::string_view("").find('a') * 0])0)[0][0]);
  return n;
}

int main() { return f(1) == 1 ? 0 : 1; }
