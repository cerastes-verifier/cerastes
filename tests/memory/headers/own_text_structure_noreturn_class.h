#ifndef OWN_TEXT_STRUCTURE_NORETURN_CLASS_H
#define OWN_TEXT_STRUCTURE_NORETURN_CLASS_H
#include <cerastes.h>

struct widget;

[[noreturn]] void widget_die(widget v);
#endif
