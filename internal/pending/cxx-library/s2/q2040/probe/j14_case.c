#include <cerastes.h>
#include <limits.h>
#define S(x) #x
#define XS(x) S(x)
int main(void)
    CERASTES_ENSURES(r, r == 17)
{
    switch (17) { case sizeof(XS(INT_MIN)): return 17; default: return 0; }
}
