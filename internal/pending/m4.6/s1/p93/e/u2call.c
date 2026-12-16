#include <vlibc/string.h>
int one(void);
int main(void)
{
    char a[3] = {1, 2, 3};
    char b[3] = {1, 2, 3};
    return one() - 1 + (__vlibc_bytes_equal(a, b, 0, 3) ? 0 : 1) + (__vlibc_byte_same(0, a, b, 3) ? 0 : 1) + (__vlibc_byte_is(0, a, 1, 3) ? 0 : 1);
}
