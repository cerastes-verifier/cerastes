#include <cerastes.h>
#include <arpa/inet.h>
struct port { int v; };
int htons(port p)
    CERASTES_ENSURES(r, r == p.v + 1);
int main()
    CERASTES_ENSURES(r, r == 4)
{
    port p{3};
    return htons(p);
}
