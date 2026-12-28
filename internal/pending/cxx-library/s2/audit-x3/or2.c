#include <cerastes.h>
#ifndef gettext
#define gettext(s) (s)
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return gettext(1);
}
