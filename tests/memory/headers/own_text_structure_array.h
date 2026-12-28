#ifndef OWN_TEXT_STRUCTURE_ARRAY_H
#define OWN_TEXT_STRUCTURE_ARRAY_H
#include <cerastes.h>

extern int own_text_table[];

void table_fill(void)
    CERASTES_REQUIRES(cerastes_owns(own_text_table))
    CERASTES_ENSURES(cerastes_owns(own_text_table));
#endif
