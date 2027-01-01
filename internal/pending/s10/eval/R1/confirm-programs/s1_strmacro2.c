#include <cerastes.h>
#define S(x) #x
#define XS(x) S(x)
int main(void)
{
    int a[2] = {0, 0};
    const char *p = XS(__CERASTES__);
    int i = p[1] == '\0' ? 0 : 5;
    return a[i];
}
