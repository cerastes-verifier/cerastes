#include <cerastes.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
int width(void)
    CERASTES_ENSURES(r, r == (int)sizeof('a'));
#ifdef __cplusplus
}
#endif
