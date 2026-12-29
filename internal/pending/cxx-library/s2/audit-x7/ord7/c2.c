#include <cerastes.h>
#include <ctype.h>
int tolower(int c) CERASTES_REQUIRES(c >= 0 && c <= 127) CERASTES_ENSURES(r, r >= 0);
static void check_(int c, const char* s) { (void)c; (void)s; }
#define CHECK(c) check_((c), "check")
#define LOWER(c) tolower((unsigned char)(c))
static int f(void) { CHECK(LOWER('A') >= 0); return 1; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
