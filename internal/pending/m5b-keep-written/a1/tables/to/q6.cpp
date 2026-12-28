#include <cerastes.h>

unsigned long f()
    CERASTES_ENSURES(r, r == 18)
{
    switch ((int)sizeof(char[sizeof __PRETTY_FUNCTION__])) { case 18: return 18; default: return 0; }
}
