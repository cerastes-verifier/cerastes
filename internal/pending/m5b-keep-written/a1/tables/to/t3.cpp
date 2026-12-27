#include <cerastes.h>

unsigned long f()
    CERASTES_ENSURES(r, r == 7)
{
    char b[sizeof(__FILE_NAME__)] = {}; return sizeof(b);
}
