#include <cerastes.h>
#include <limits.h>
#define S(x) #x
#define XS(x) S(x)
int n(void)
    CERASTES_ENSURES(r, r == 1)
{
    return _Generic((char(*)[sizeof(XS(CHAR_MAX))])0, char(*)[4]: 1, default: 2);
}
int main(void)
{
    return n();
}
