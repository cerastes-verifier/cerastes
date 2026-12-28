#ifndef OWN_TEXT_STRUCTURE_POINTER_MEMBER_H
#define OWN_TEXT_STRUCTURE_POINTER_MEMBER_H
#include <cerastes.h>

struct widget;
struct widget_ops {
  void (*f)(struct widget v);
};
#endif
