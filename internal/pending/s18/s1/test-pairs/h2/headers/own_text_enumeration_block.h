#ifndef OWN_TEXT_ENUMERATION_BLOCK_H
#define OWN_TEXT_ENUMERATION_BLOCK_H
#include <cerastes.h>

enum e;

void mode_put(enum e *p)
    CERASTES_REQUIRES(cerastes_owns_block(p));
#endif
