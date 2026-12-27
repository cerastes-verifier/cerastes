#ifndef OWN_TEXT_BASE_FILE_H
#define OWN_TEXT_BASE_FILE_H
#include <cerastes.h>

#define OWN_TEXT_BASE __BASE_FILE__

int cap(void)
    CERASTES_ENSURES(r, r == 3);
#endif
