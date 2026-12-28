#ifndef OWN_TEXT_STRUCTURE_EXTERN_SCALAR_H
#define OWN_TEXT_STRUCTURE_EXTERN_SCALAR_H
#include <cerastes.h>

extern int own_text_counter;

void counter_bump(void)
    CERASTES_REQUIRES(cerastes_owns(own_text_counter) && own_text_counter < 10)
    CERASTES_ENSURES(cerastes_owns(own_text_counter));
#endif
