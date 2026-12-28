#ifndef OWN_TEXT_STRUCTURE_NORETURN_TYPEDEF_H
#define OWN_TEXT_STRUCTURE_NORETURN_TYPEDEF_H
#include <cerastes.h>

struct widget;
typedef struct widget widget_value;

void widget_die(widget_value v) __attribute__((noreturn));
#endif
