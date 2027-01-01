#include <cerastes.h>
#include <stddef.h>
static const int tab[3] = {1, 2, 3};
int get(int i)
CERASTES_REQUIRES(0 <= i && i < 3)
CERASTES_ENSURES(r, r >= 1)
{
    return tab[i];
}
size_t len(const char *s)
CERASTES_REQUIRES(cerastes_string(s))
CERASTES_ENSURES(cerastes_string(s))
{
    size_t n = 0;
    if (s[0] != '\0')
    {
        n = 1;
    }
    return n;
}
int main(void)
{
    int v = get(1);
    size_t c = len("abc");
    CERASTES_CHECK(v == 2);
    CERASTES_CHECK(c == 1);
    return 0;
}
