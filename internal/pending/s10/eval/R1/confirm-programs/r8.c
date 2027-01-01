#include <cerastes.h>
typedef int fi(void);
__attribute__((pure)) fi g;
int g(void)
{
    return 0;
}
int main(void)
{
    return g();
}
