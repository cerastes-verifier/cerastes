#include <cerastes.h>
typedef int fi(void);
inline fi g;
int g(void)
{
    return 0;
}
int main(void)
{
    return g();
}
