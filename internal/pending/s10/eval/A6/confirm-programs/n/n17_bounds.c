#include <cerastes.h>
#include <stddef.h>
/* an ordinary check that a header's union is as large as the most aligned type */
union cell { max_align_t m; unsigned char raw[16]; };
int main(void)
{
    unsigned char seen[17] = {0};
    size_t n = sizeof(union cell);
    if (n <= 64)
    {
        return seen[n];
    }
    return 0;
}
