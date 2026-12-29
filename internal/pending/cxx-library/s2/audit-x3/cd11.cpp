#include <cerastes.h>
#include <netinet/in.h>
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
%:ifdef ntohl
    return 2;
#else
    return 1;
#endif
}
