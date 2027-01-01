#include <cerastes.h>
int main(void)
{
    int a[1] = {0};
    const char *t = __TIME__;
    const char *d = __DATE__;
    return a[0] + (t[0] == '2') + (d[0] == 'D');
}
