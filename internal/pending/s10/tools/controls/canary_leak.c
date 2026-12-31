// bench-witness: LEAK 1 block(s)
// One lost block, which leaks(1) and LeakSanitizer can miss.
#include <stdlib.h>

int main(void)
{
    int *p = (int *)malloc(sizeof(int));
    if (p == NULL)
    {
        return 0;
    }
    *p = 1;
    return 0;
}
