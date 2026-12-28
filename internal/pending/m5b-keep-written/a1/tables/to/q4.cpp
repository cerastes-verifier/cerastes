#include <cerastes.h>

unsigned long f()
    CERASTES_ENSURES(r, r == 4)
{
    char s[] = "abc"; char t[sizeof s] = {}; return sizeof(t) + s[0] - 97;
}
