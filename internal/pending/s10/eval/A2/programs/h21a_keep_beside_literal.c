#include <cerastes.h>
#include <stddef.h>
#include <string.h>
void keepr(const char *s, int n)
CERASTES_REQUIRES(cerastes_reads_range(s, n) && n > 0)
{
}
size_t user(char *buf)
CERASTES_REQUIRES(cerastes_owns_range(buf, 4))
CERASTES_ENSURES(cerastes_owns_range(buf, 4))
{
    size_t l = strlen("abc");
    keepr(buf, 4);
    return l;
}
int main(void)
{
    char b[4] = "abc";
    size_t l = user(b);
    b[0] = 'x';
    CERASTES_CHECK(l == 3);
    return 0;
}
