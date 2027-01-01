#include <cerastes.h>
typedef int fi(void);
[[nodiscard]] fi g;
int g(void)
{
    return 0;
}
int main(void)
{
    return g();
}
