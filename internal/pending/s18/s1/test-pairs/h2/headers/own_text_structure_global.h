#ifndef OWN_TEXT_STRUCTURE_GLOBAL_H
#define OWN_TEXT_STRUCTURE_GLOBAL_H
#include <cerastes.h>

struct widget;

extern struct widget *own_text_global CERASTES_OWNING;

void global_keep(void)
    CERASTES_REQUIRES(cerastes_owns(own_text_global))
    CERASTES_ENSURES(cerastes_owns(own_text_global) && own_text_global == cerastes_old(own_text_global));
#endif
