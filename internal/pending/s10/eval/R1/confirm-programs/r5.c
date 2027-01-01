#include <cerastes.h>
typedef int T[2];
int main(void)
{
    register T a = {0, 1};
    return a[0];
}
