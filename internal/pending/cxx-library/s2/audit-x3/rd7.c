#include <cerastes.h>
#include <limits.h>
#define C2(a, b) a##b
#define CAT(a, b) C2(a, b)
static const unsigned char d[] = {
#embed "32767" limit(CAT(__SCHAR_MAX__, 0) == 1270 ? 1 : 2)
};
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return sizeof d;
}
