#include <cerastes.h>
#include <stdnoreturn.h>
#include <stdlib.h>
typedef void handler(int code);
noreturn handler fatal;
void fatal(int code)
{
    if (code > 0)
    {
        exit(code);
    }
}
int main(void)
{
    int a[1] = {0};
    int i = 0;
    fatal(0);
    return a[i];
}
