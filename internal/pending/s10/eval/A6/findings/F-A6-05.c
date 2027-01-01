#include <cerastes.h>
#include <stdarg.h>
int main(void)
{
    int a[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    unsigned long n = sizeof(va_list);
    if (n >= 8UL && n <= 32UL)
    {
        return a[(32UL - n) + 8UL];
    }
    return 0;
}
