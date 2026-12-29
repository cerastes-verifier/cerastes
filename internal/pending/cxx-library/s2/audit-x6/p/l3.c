#include <cerastes.h>
#include <arpa/inet.h>
#define S2(a) #a
#define S1(a) S2(a)
#define STR S1
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    const char* p = STR(htons(3));
    return p[0] == 'h' ? 1 : 2;
}
