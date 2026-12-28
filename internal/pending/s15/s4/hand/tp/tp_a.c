// T-P2 (a): main reads *gp after program_start; gp is declared with a mutable stand-in target, hand-edited to the read-only array
#include <cerastes.h>

static const int K[3] = {5, 6, 7};
static int M[3] = {50, 60, 70};
static const int *gp = M;

int use_K(void)
{
    return K[1];
}

int main(void)
{
    int a = use_K();
    int b = *gp;
    int c = gp[1];
    CERASTES_CHECK(b == 5 && c == 6);
    return 0;
}
