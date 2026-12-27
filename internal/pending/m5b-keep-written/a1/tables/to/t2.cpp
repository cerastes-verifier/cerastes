#include <cerastes.h>
unsigned long f()
    CERASTES_ENSURES(r, r == 115)
{
    char b[sizeof(__FILE__)] = {};
    return sizeof(b);
}
