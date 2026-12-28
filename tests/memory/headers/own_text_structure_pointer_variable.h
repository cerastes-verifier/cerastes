#ifndef OWN_TEXT_STRUCTURE_POINTER_VARIABLE_H
#define OWN_TEXT_STRUCTURE_POINTER_VARIABLE_H
#include <cerastes.h>

struct widget;

inline void (*own_text_widget_hook)(widget v) = nullptr;
#endif
