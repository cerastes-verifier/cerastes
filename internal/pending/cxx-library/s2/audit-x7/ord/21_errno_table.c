#include <cerastes.h>
#include <errno.h>
#define CASE(e) case e: return 1;
#define CASE_STR(e) case e: return #e[0] == 'E';
static int known(int e) CERASTES_ENSURES(r, r == 0 || r == 1) { switch (e) { CASE(ENOENT) CASE(EINVAL) default: return 0; } }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return ENOENT == 2;
}
