#include <cerastes.h>
#include <arpa/inet.h>
struct htons { int v; };
int main()
    CERASTES_ENSURES(r, r == 3)
{
    return htons(3).v;
}
