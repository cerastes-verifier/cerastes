#include <cerastes.h>
#define S(x) #x
#define XS(x) S(x)
int main(void)
{
    int a[3] = {0, 0, 0};
    return a[sizeof(XS(__CERASTES__))];
}
