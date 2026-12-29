#include <cerastes.h>
#include <string.h>
#define GLUE(a, b) a##b
#define PFX(n) GLUE(my_, n)
int PFX(len)(int x) { return x; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
