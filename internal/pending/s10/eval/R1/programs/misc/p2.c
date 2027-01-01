#include <cerastes.h>
enum { A = 5 };
int main(void)
{
    int a[1] = {0};
    CERASTES_CHECK(sizeof(enum { A = 0 }) == 4);
    return a[A];
}
