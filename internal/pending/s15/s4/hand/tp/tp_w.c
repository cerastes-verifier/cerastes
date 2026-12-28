// T-P2 must-fail: a write through gp that still points at the const array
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
    *(int *)gp = 1;
    return 0;
}
