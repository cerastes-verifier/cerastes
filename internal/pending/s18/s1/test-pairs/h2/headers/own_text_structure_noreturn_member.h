#ifndef OWN_TEXT_STRUCTURE_NORETURN_MEMBER_H
#define OWN_TEXT_STRUCTURE_NORETURN_MEMBER_H
#include <cerastes.h>

struct widget;
struct widget_ops {
  int (*take)(struct widget v, int k);
};

_Noreturn void ops_run(struct widget_ops *o);
#endif
