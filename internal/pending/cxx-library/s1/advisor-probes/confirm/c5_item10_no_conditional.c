// item 10 as drafted refuses only a test in a conditional: here none stands.  The front end: a[+ 0]; gcc and clang: a[1 + 0]
#define NE(...) __VA_OPT__(1) + 0
#include <stdlib.h>
int main(void)
{
    int a[1] = {0};
    return a[NE(CERASTES_H)];
}
