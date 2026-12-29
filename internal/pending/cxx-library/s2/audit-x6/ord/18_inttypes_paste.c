#include <cerastes.h>
#include <inttypes.h>
#include <limits.h>
#define U(x) UINT##x##_MAX
#define TYPE(n) int##n##_t
#define CHECK(n) (sizeof(TYPE(n)) * CHAR_BIT == n)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    TYPE(32) v = 1;
    return CHECK(32) && v < INT_MAX && U(32) == UINT_MAX;
}
