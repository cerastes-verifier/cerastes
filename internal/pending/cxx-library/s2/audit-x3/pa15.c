#include <cerastes.h>
#include <limits.h>
#define CAT_(a, b) a##b
#define CAT(a, b) CAT_(a, b)
_Static_assert(sizeof(char[CAT(SCHAR_MAX, 0)]) == 1270 || 1, "x");
enum { K = CAT(__SCHAR_MAX__, 0) };
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return K == 1270;
}
