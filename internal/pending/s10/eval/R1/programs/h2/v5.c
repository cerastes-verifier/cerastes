#include <cerastes.h>
int main(void)
{
    extern long a;
    return (int)(a >> 32);
}
int a = 0;
int b = 7;
