#ifndef OWN_TEXT_EXTERN_C_H
#define OWN_TEXT_EXTERN_C_H
#include <cerastes.h>

#ifdef __cplusplus
extern "C" {
#endif

int cap(void)
    CERASTES_ENSURES(r, r == 3);

#ifdef __cplusplus
}
#endif
#endif
