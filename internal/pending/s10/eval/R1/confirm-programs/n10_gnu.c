#include <cerastes.h>
#include <stdlib.h>
__attribute__((noreturn)) void die(void);
void die(void)
{
    exit(0);
}
__typeof__(die) tick;
int main(void)
{
    int a[1] = {0};
    int i = 5;
    tick();
    return a[i];
}
