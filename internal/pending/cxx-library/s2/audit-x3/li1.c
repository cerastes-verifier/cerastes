#include <cerastes.h>
#define F(x) (x)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return F(
      __LINE__
    ) == 8;
}
