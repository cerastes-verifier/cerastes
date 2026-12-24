#include <cerastes.h>
#include <stddef.h>
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
char *strcpy(char *d, const char *s)
    CERASTES_REQUIRES(cerastes_live(d))
    CERASTES_ENSURES(cerastes_live(d));
int main(void)
{
    static char s[4];
    strcpy(s, "a");
    *get() = 1;
    return 0;
}
