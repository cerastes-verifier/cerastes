#ifndef OWN_TEXT_STRUCTURE_UNCOVERED_MEMBER_H
#define OWN_TEXT_STRUCTURE_UNCOVERED_MEMBER_H
#include <cerastes.h>

struct widget;
struct handle {
  struct widget *in CERASTES_OWNING;
};

void handle_pass(struct handle *h)
    CERASTES_REQUIRES(h != nullptr);
#endif
