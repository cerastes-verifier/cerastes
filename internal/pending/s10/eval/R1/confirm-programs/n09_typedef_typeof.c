#include <cerastes.h>
#include <stdlib.h>
[[noreturn]] void die(void);
void die(void)
{
    exit(0);
}
typedef __typeof__(die) handler;
handler tick;
int main(void)
{
    int a[1] = {0};
    int i = 5;
    tick();
    return a[i];
}
