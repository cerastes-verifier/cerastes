#include <cerastes.h>
#define DROP(x)
int main(void)
{
    int a[1] = {0};
    DROP(1
#define Z 5
    )
#ifdef Z
    int i = 5;
#else
    int i = 0;
#endif
    return a[i];
}
