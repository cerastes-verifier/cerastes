#include <cerastes.h>
#define L __LINE__
#define F(x, y) L
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return F(1,
      1
    ) == 8;
}
