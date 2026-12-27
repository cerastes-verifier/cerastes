#include <cerastes.h>

unsigned long f()
    CERASTES_ENSURES(r, r == 36)
{
    char b[sizeof(__VERSION__)] = {}; return sizeof(b);
}
