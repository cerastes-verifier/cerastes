#include <cerastes.h>
typedef int fi(void);
fi g __asm__("other");
int g(void)
{
    return 0;
}
int main(void)
{
    return g();
}
