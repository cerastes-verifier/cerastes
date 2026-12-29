#include <cerastes.h>
#include <stdio.h>
#include <limits.h>
#include <assert.h>
#define LOG(level, fmt, ...) do { if ((level) <= 1) { } } while (0)
#define STR_(x) #x
#define STR(x) STR_(x)
#define WHERE __FILE__ ":" STR(1)
#define MAX_LEN 80
int f(int n)
    CERASTES_REQUIRES(n >= 0 && n < INT_MAX)
    CERASTES_ENSURES(r, r == n + 1)
{
    LOG(1, "n %d of %d", n, INT_MAX);
    assert(n < INT_MAX);
    return n + 1;
}
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
