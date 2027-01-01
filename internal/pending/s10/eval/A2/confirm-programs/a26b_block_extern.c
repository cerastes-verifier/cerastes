#include <cerastes.h>
#include <stddef.h>
struct P { int a; int b; };
int g = 1;
static int g1 = 1;
static int g2 = 2;
static int *gp = &g1;
static struct P gs = {1, 2};
void keep3(void)
CERASTES_REQUIRES(cerastes_reads(g1) && cerastes_reads(g2) && cerastes_reads(gp) && cerastes_reads(*gp))
{ }
void own2(void)
CERASTES_REQUIRES(cerastes_owns(g1) && cerastes_reads(gp) && cerastes_owns(*gp))
CERASTES_ENSURES(cerastes_owns(g1) && cerastes_reads(gp) && gp == cerastes_old(gp) && cerastes_owns(*gp))
{ g1 = 1; *gp = 2; CERASTES_CHECK(g1 == 1); }
void keepm(void)
CERASTES_REQUIRES(cerastes_reads(gs.a) && cerastes_reads(gs.b))
{ }
int use_g(void) CERASTES_REQUIRES(cerastes_owns(g1) && cerastes_owns(g2) && cerastes_owns(gp) && gp == &g1)
{
    keep3();
    keep3();
    CERASTES_CHECK(g1 + g2 == *gp + g2);
    g2 = 5; // BAD 1
    return 0;
}
int use_own(void) CERASTES_REQUIRES(cerastes_owns(g1) && cerastes_owns(gp) && gp == &g1)
{
    own2(); // BAD 2
    return 0;
}
int use_m(void) CERASTES_REQUIRES(cerastes_owns(gs))
{
    keepm();
    keepm();
    gs.a = 3; // BAD 3
    return 0;
}
int main(void)
{
    int *p = &g;
    {
        extern int g;
        g = 2;
        CERASTES_CHECK(*p == 1); // BAD 4
    }
    return 0;
}
