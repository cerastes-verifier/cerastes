#include <cerastes.h>
#include <stddef.h>
static int n;
int down(int k)
    CERASTES_DECREASES(n + k);
