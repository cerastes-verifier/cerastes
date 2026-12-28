#include <cerastes.h>
int main(void)
    CERASTES_ENSURES(r, r == 2)
{
#if __has_include(<stdfix.h>)
    return 1;
#else
    return 2;
#endif
}
