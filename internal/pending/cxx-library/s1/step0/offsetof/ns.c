#include <string.h>
#include <cerastes.h>
int f(void) CERASTES_ENSURES(r, r == 1)
{
#ifdef offsetof
    return 1;
#else
    return 2;
#endif
}
int main(void) { return f(); }
