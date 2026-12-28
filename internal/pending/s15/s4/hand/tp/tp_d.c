// T-P2 (d),(f): loops, two pointer globals to one block, a scalar block and a structure block
#include <cerastes.h>

struct S
{
    int x;
    int y;
};

static const int K[3] = {5, 6, 7};
static int M[3] = {50, 60, 70};
static const int *gp = M;
static const int *gq = M;
static const int K2 = 9;
static int g = 90;
static const int *gs = &g;
static const struct S S0 = {1, 2};
static struct S MS = {10, 20};
static const struct S *gt = &MS;

int use_blocks(void)
{
    const int *p = &K2;
    return K[0] + *p + S0.x;
}

int main(void)
{
    int sum = 0;
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 3 && gp == M && 0 <= sum && sum <= 60 * i)
    CERASTES_DECREASES(3 - i)
    while (i < 3)
    {
        sum += gp[i];
        i++;
    }
    int two = gp[0] + gq[1];
    int sc = *gs;
    int st = gt->y;
    CERASTES_CHECK(two == 11 && sc == 9 && st == 2);
    return 0;
}
