#include <cerastes.h>
#include <limits.h>
#include <assert.h>
#define NARG_(a, b, c, N, ...) N
#define NARG(...) NARG_(__VA_ARGS__, 3, 2, 1, 0)
#define CAT_(a, b) a##b
#define CAT(a, b) CAT_(a, b)
#define SUM_1(a) (a)
#define SUM_2(a, b) ((a) + (b))
#define SUM(...) CAT(SUM_, NARG(__VA_ARGS__))(__VA_ARGS__)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return SUM(SHRT_MAX, 1) == 32768;
}
