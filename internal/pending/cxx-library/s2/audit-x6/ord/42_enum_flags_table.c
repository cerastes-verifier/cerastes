#include <cerastes.h>
#include <limits.h>
#include <stdint.h>
#include <assert.h>
#define FLAG_LIST(X) X(READ, 0) X(WRITE, 1) X(EXEC, 2)
#define X(n, b) FLAG_##n = 1 << b,
enum flags { FLAG_LIST(X) };
#undef X
#define FLAG(n) FLAG_##n
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    int f = FLAG(READ) | FLAG(WRITE);
    assert(f <= INT_MAX && FLAG(EXEC) < UCHAR_MAX);
    return f == 3;
}
