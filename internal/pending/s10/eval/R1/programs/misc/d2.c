#include <cerastes.h>
int main(void)
{
    int a[1] = {0};
    CERASTES_CHECK(1 == 1
#define Z 5
    );
#ifdef Z
    int i = 5;
#else
    int i = 0;
#endif
    return a[i];
}
