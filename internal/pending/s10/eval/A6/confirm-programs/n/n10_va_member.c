#include <cerastes.h>
#include <stdarg.h>
struct fmt { const char *f; va_list ap; };
int main(void)
{
    int a[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    unsigned long n = sizeof(struct fmt);
    if (n >= 16UL && n <= 40UL)
    {
        return a[40UL - n];
    }
    return 0;
}
