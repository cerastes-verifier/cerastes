#include <cerastes.h>
enum E0 { E0_A, E0_B };
int main(void)
{
    int a[1] = {0};
    enum E0 e = E0_A;
    int i = (e - 1 < 0) ? 0 : 5;
    return a[i];
}
