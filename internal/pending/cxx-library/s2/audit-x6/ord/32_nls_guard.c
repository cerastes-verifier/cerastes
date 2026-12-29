#include <cerastes.h>
#include <libintl.h>
#ifndef _
#define _(s) gettext(s)
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
