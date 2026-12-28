#ifndef PLACE_H
#define PLACE_H
#include <cerastes.h>
#define OWNS_PLACE(x) CERASTES_REQUIRES(cerastes_owns(x)) CERASTES_ENSURES(cerastes_owns(x))
#endif
