#include <cerastes.h>
#include <ctype.h>
#undef toupper
#define gettext(s) s
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
