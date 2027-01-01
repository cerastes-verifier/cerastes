#include <cerastes.h>
typedef int A[];
int main(void)
{
    A a = {1, 2};
    A b = {1, 2, 3};
    CERASTES_CHECK(sizeof a == 8);
    CERASTES_CHECK(sizeof b == 12);
    return a[1] - 2 + b[2] - 3;
}
