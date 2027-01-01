#include <cerastes.h>
#define S(x) #x
#define XS(x) S(x)
#define MYMAC 1
int main(void)
{
    int a[3] = {0, 0, 0};
    return a[sizeof(XS(MYMAC))];
}
