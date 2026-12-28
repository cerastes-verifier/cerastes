// T-P2 (c): gp reassigned, in main and in callees
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {5, 6, 7};
static int M[3] = {50, 60, 70};
static int g = 1;
static const int *gp = M;

int use_K(void)
{
    return K[1];
}

void set_g(void)
    CERASTES_REQUIRES(cerastes_owns(gp))
    CERASTES_ENSURES(cerastes_owns(gp) && gp == &g)
{
    gp = &g;
}

void set_unknown(void)
    CERASTES_REQUIRES(cerastes_owns(gp))
    CERASTES_ENSURES(cerastes_owns(gp))
{
    gp = &g;
}

void nothing(void)
{
}

int main_local(void)
    CERASTES_REQUIRES(cerastes_owns(gp))
    CERASTES_ENSURES(cerastes_owns(gp))
{
    return 0;
}

int main(void)
{
    nothing();
    int before = gp[1];
    CERASTES_CHECK(before == 6);
    gp = &g;
    int x = gp[1];
    return x;
}
