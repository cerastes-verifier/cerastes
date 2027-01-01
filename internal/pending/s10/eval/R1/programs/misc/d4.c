#include <cerastes.h>
#define DROP(x)
int main(void)
{
    int a[1] = {0};
    int i = 0;
    DROP(1
#if 1
    )
    i = 5;
#else
    )
#endif
    return a[i];
}
