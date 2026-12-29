#include <cerastes.h>
#define C(a, b) a##b
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return C(__cpp_const, expr) == 201907L ? 1 : 2;
}
