#include <cerastes.h>
struct catalog { int n; };
static const char* gettext(const char* s) { return s; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
