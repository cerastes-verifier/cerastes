#include <vlibc/string.h>
int one(void);
int main(void)
{
    char a[3] = {1, 2, 3};
    char b[3] = {1, 2, 3};
    return one() - 1 + (memcmp(a, b, 3) != 0);
}
