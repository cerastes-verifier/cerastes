// T-P2 (c): a callee reassigns gp; the read must fail or give the other object's value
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

int via_value(void)
    CERASTES_REQUIRES(cerastes_owns(gp) && cerastes_reads(g) && g == 1)
    CERASTES_ENSURES(r, cerastes_owns(gp) && cerastes_reads(g))
{
    set_g();
    return *gp;
}

int main_value(void)
    CERASTES_REQUIRES(cerastes_owns(gp) && cerastes_reads(g) && g == 1)
    CERASTES_ENSURES(r, cerastes_owns(gp) && cerastes_reads(g))
{
    set_g();
    int x = *gp;
    CERASTES_CHECK(x == 5);
    return 0;
}

int main(void)
{
    set_unknown();
    int x = gp[1];
    return x;
}
