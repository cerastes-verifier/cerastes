#include <cstdlib>
int main()
{
    int a[1] = {0};
#ifdef CERASTES_REQUIRES
    return a[0];
#else
    return a[1];
#endif
}
