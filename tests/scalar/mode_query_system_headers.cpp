// expect: verified
// expect: native-ok
// Pins: record 0020, question 1610: what a system header asks for itself is its own (`<string_view>`, `<numeric>` and `<algorithm>` ask for the mode), and the names are no query in a comment, a string or a skipped group: std::is_constant_evaluated, __builtin_constant_p, consteval
#include <algorithm>
#include <numeric>
#include <string_view>
#include <cerastes.h>

/* __builtin_is_constant_evaluated, __builtin_object_size, __builtin_dynamic_object_size */
static_assert(sizeof(int) == 4, "consteval __builtin_constant_p std::is_constant_evaluated");

#if 0
static_assert(__builtin_constant_p(3));
consteval int never() { return std::is_constant_evaluated(); }
#endif

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  return n;
}
