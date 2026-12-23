#include <cerastes.h>
int f()
{
    const int c = 1;
    int *p = nullptr;
    int **pp = &p;
    const int **cpp = nullptr;
    cpp = pp;
    *cpp = &c;
    *p = 2;
    return c;
}
