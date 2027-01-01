#include <cerastes.h>
#define DROP(x)
#define Z 0
int main(void)
{
    int a[1] = {0};
    DROP(1
#undef Z
#define Z 5
    )
    return a[Z];
}
