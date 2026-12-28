#include <cerastes.h>

unsigned long f()
    CERASTES_ENSURES(r, r == 25)
{
    char b[sizeof(__TIMESTAMP__)] = {}; return sizeof(b);
}
