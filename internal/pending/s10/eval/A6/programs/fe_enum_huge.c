#include <cerastes.h>
enum EHUGE { EH_A = 0x100000000 };
int main(void)
{
    int a[1] = {0};
    int i = (EH_A - 0x100000001 < 0) ? 0 : 5;
    return a[i];
}
