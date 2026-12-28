#include <cerastes.h>
#include <limits.h>
#define A2(a, b, n, ...) n
#define COUNT(...) A2(__VA_ARGS__, 2, 1)
#define IS_P(...) ~, 1
#define SECOND(a, b, ...) b
#define CHECK(...) SECOND(__VA_ARGS__, 0, 0)
#define PAREN(x) CHECK(IS_P x)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return PAREN(CHAR_MAX);
}
