// T-P2 (d): an external mutable pointer global in C++ (value unknown at main's start) and a loop that assigns gp
#include <cerastes.h>

static const int K[3] = {5, 6, 7};
static int M[3] = {50, 60, 70};
static int g = 1;
const int *ep = M;
static const int *gp = M;

int use_K(void)
{
    return K[1];
}

int main(void)
{
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 2)
    CERASTES_DECREASES(2 - i)
    while (i < 2)
    {
        gp = &g;
        i++;
    }
    return gp[1] + *ep;
}
