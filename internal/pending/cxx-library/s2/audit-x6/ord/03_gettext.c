#include <cerastes.h>
#include <libintl.h>
#include <stdio.h>
#ifdef ENABLE_NLS
#define _(s) gettext(s)
#else
#define _(s) (s)
#endif
#define N_(s) s
#define P_(a, b, n) ngettext(a, b, n)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
