#include <cerastes.h>
#include <climits>
#include <cfloat>
#include <cstdint>
#include <cinttypes>
#include <cstddef>
#include <atomic>
#include <limits>
#include <version>
#define CAT_(a, b) a##b
#define CAT(a, b) CAT_(a, b)
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define NODISCARD [[nodiscard]]
#if defined(__cpp_consteval) && __cpp_consteval >= 201811L
#define HAS_CONSTEVAL 1
#else
#define HAS_CONSTEVAL 0
#endif
#if __cplusplus >= 202002L && defined(__cpp_lib_span) && defined(__cpp_concepts)
#define HAS_SPAN 1
#else
#define HAS_SPAN 0
#endif
#if __cpp_if_constexpr >= 201606L
#define IFC 1
#endif
#if __cpp_exceptions
#define THROWS 1
#endif
NODISCARD int f(int x)
    CERASTES_REQUIRES(x < INT_MAX)
    CERASTES_ENSURES(r, r == x + 1)
{
    int CAT(v, 1) = x;
    return v1 + 1;
}
int main()
    CERASTES_ENSURES(r, r == 0)
{
    std::int64_t big = INT64_C(5);
    if (f(1) != 2) return 1;
    if (MAX(big, INT64_MAX) != INT64_MAX) return 2;
    return 0;
}
