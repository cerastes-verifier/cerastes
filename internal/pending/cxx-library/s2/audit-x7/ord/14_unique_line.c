#include <cerastes.h>
#include <limits.h>
#define CAT_(a, b) a##b
#define CAT(a, b) CAT_(a, b)
#define UNIQUE(p) CAT(p, __LINE__)
#define STATIC_CHECK(c) enum { UNIQUE(static_check_) = 1 / !!(c) }
STATIC_CHECK(sizeof(int) == 4);
STATIC_CHECK(CHAR_BIT == 8);
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    int UNIQUE(tmp) = 1;
    return 1;
}
