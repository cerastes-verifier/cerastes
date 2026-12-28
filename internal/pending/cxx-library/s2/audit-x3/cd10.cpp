#include <cerastes.h>
#include <cctype>
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
#ifdef toupper
    return 2;
#else
    return 1;
#endif
}
