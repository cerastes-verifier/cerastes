#include <cerastes.h>
#include <libintl.h>
#include <stdio.h>
#define _(s) gettext(s)
#define N_(s) s
#define STR(x) #x
#define MSG(id) msg_##id
static int MSG(hello)(void) CERASTES_ENSURES(r, r == 1) { return 1; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return MSG(hello)();
}
