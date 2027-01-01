#include <cerastes.h>
#define Y 1
int main(void)
{
    int a[1] = {0};
#ifdef NOT_DEFINED_ANYWHERE
    int i = 1;
#elifdef Y
    int i = 5;
#endif
#ifndef Y
    int i = 0;
#elifndef Y
    int i = 0;
#elifdef Z
    int i = 0;
#else
    int j = 0;
#endif
    return a[i];
}
