#include <cerastes.h>
int main(void)
{
    int a[3] = {0, 0, 0};
    return a[sizeof("é")];
}
