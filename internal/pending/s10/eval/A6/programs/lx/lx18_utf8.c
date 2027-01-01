#include <cerastes.h>
int main(void)
{
    const char *s = "é";
    const char *t = "\u00e9";
    const char *x = "\xff";
    CERASTES_CHECK(sizeof("é") == 3 && sizeof("\u00e9") == 3);
    CERASTES_CHECK(s[0] == -61 && s[1] == -87 && t[0] == -61 && x[0] == -1);
    return 0;
}
