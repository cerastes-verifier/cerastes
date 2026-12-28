#include <cerastes.h>
#include <arpa/nameser.h>
#define C2(a, b) a##b
#define CAT(a, b) C2(a, b)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return CAT(__WCHAR_MAX, U) == 2147483647u;
}
