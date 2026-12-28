#include <cerastes.h>

unsigned long f()
    CERASTES_ENSURES(r, r == 12)
{
    char b[sizeof(__DATE__)] = {}; return sizeof(b);
}
