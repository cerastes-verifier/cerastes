#include <cerastes.h>
#include <limits.h>
#include <assert.h>
#define CAT_(a, b) a##b
#define CAT(a, b) CAT_(a, b)
#define TEST(name, limit) static int CAT(test_, name)(int v) CERASTES_ENSURES(r, r == (v < limit)) { return v < limit; }
#define CHECKED_ADD(T, a, b) CAT(add_, T)(a, b, INT_MAX)
#define DEF_CLAMP(T, LO, HI) \
    static T CAT(clamp_, T)(T v) CERASTES_ENSURES(r, r >= LO && r <= HI) { return v < LO ? LO : v > HI ? HI : v; }
#define DEF_MAX(T, M) static T T##_max(void) CERASTES_ENSURES(r, r == M) { return M; }
TEST(a, 5)
TEST(b, INT_MAX)
DEF_CLAMP(int, INT_MIN, INT_MAX)
DEF_CLAMP(short, SHRT_MIN, SHRT_MAX)
DEF_MAX(int, INT_MAX)
int main(void) { return 0; }
