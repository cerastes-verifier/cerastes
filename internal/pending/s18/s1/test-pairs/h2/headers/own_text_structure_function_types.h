#ifndef OWN_TEXT_STRUCTURE_FUNCTION_TYPES_H
#define OWN_TEXT_STRUCTURE_FUNCTION_TYPES_H
#include <cerastes.h>

struct widget {
  int n;
};

typedef int widget_fn(struct widget v);

struct widget_ops {
  int (*get)(struct widget v);
};

extern int (*own_text_widget_hook)(struct widget v);
#endif
