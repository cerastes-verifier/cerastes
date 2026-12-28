// T-P2 (c): gp set to null, then read
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {5, 6, 7};
static int M[3] = {50, 60, 70};
static const int *gp = M;

int use_K(void)
{
    return K[1];
}

int main(void)
{
    gp = NULL;
    int x = *gp;
    return x;
}
