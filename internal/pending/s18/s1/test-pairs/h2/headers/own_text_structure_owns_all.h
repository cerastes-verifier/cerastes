#ifndef OWN_TEXT_STRUCTURE_OWNS_ALL_H
#define OWN_TEXT_STRUCTURE_OWNS_ALL_H
#include <cerastes.h>

#define OWN_TEXT_OWNS_ALL(p) CERASTES_REQUIRES(cerastes_owns(*p))
#endif
