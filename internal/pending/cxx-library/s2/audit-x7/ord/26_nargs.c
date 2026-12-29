#include <cerastes.h>
#include <stdint.h>
#define NARG_(a, b, c, n, ...) n
#define NARG(...) NARG_(__VA_ARGS__, 3, 2, 1, 0)
#define CAT_(a, b) a##b
#define CAT(a, b) CAT_(a, b)
#define SUM1(a) (a)
#define SUM2(a, b) ((a) + (b))
#define SUM3(a, b, c) ((a) + (b) + (c))
#define SUM(...) CAT(SUM, NARG(__VA_ARGS__))(__VA_ARGS__)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return SUM(1, 2, 3) == 6 && SUM(1) == 1;
}
