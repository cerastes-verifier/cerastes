#include <cerastes.h>
#define F(x, y) (x)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return F(__LINE__,
      1
    ) == 7;
}
