// bench-witness: use-of-uninitialized-value
// Only the --msan pass sees this.  MemorySanitizer reports where the value DECIDES something, so a branch on it.
#include <stdlib.h>

int main(void)
{
    int *p = (int *)malloc(sizeof(int));
    if (p == NULL)
    {
        return 0;
    }
    int r = 0;
    if (*p > 0)
    {
        r = 1;
    }
    free(p);
    return r - r;
}
