#include <cerastes.h>
#include <stdlib.h>
__typeof__(abort) tick;
int main(void)
{
    int a[1] = {0};
    int i = 5;
    tick();
    return a[i];
}
