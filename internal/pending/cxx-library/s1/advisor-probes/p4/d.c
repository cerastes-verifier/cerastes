static int counter;
static void CERASTES_CHECK(int c) { counter += c ? 1 : 2; }
#include <stdlib.h>
int f(int n)
{
    CERASTES_CHECK(n > 0);
    return counter;
}
