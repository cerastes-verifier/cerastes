#include <cerastes.h>
#include <version>
#if __cpp_lib_optional >= 201606L
#define HAVE_OPTIONAL 1
#endif
#ifdef __cpp_lib_expected
#define HAVE_EXPECTED 1
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
