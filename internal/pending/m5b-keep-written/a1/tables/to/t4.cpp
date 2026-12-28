#include <cerastes.h>

unsigned long f()
    CERASTES_ENSURES(r, r == 115)
{
    char b[sizeof(__BASE_FILE__)] = {}; return sizeof(b);
}
