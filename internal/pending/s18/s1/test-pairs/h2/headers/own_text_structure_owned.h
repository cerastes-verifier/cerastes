#ifndef OWN_TEXT_STRUCTURE_OWNED_H
#define OWN_TEXT_STRUCTURE_OWNED_H
#include <cerastes.h>

#define OWN_TEXT_OWNED(p) CERASTES_REQUIRES(cerastes_owns_block(p)) CERASTES_ENSURES(cerastes_owns_block(p))
#endif
