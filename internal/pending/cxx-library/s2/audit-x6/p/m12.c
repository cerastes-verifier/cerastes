#include <cerastes.h>
#include <ctype.h>
#if __has_include(<ctype.h>) && defined/**/toupper
#define R 2
#else
#define R 1
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return R;
}
