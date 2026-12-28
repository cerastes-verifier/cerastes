#ifndef OWN_TEXT_STRUCTURE_BY_VALUE_RESULT_H
#define OWN_TEXT_STRUCTURE_BY_VALUE_RESULT_H
#include <cerastes.h>

struct widget;

struct widget widget_make(int k)
    CERASTES_REQUIRES(0 <= k);
#endif
