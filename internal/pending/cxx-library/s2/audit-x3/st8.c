#include <cerastes.h>
#include <limits.h>
#define S(x) #x
#define XS(x) S(x)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    switch (sizeof(XS(SHRT_MAX))) { case 6: return 1; default: return 2; }
}
