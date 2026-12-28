#include <cerastes.h>
enum { L = sizeof(__FILE__) };
unsigned long f()
    CERASTES_ENSURES(r, r == 115)
{
    return L;
}
