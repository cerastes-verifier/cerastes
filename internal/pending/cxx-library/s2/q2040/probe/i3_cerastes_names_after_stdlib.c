#include <stdlib.h>
#ifdef CERASTES_ENSURES
#define ANSWER 1
#else
#define ANSWER 2
#endif
#include <cerastes.h>
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return ANSWER;
}
