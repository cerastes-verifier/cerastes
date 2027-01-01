#include <cerastes.h>
#include <stdlib.h>
void die(void);
__typeof__(die) tick;
_Noreturn void die(void);
void die(void)
{
    exit(0);
}
int main(void)
{
    int a[1] = {0};
    int i = 5;
    tick();
    return a[i];
}
