#include <cerastes.h>
typedef int query(int);
query stop;
query get;
int get(int x) CERASTES_REQUIRES(x >= 0);
_Noreturn int stop(int);
int main(void)
{
    int r = get(1);
    CERASTES_CHECK(r == 12345);
    return 0;
}
