#include <cerastes.h>
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
#define NODISCARD [[nodiscard]]
#elif defined(__GNUC__)
#define NODISCARD __attribute__((warn_unused_result))
#else
#define NODISCARD
#endif
#ifndef __has_attribute
#define __has_attribute(x) 0
#endif
NODISCARD static int f(void) CERASTES_ENSURES(r, r == 1) { return 1; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return f();
}
