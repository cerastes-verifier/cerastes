#ifndef OWN_TEXT_STRUCTURE_MEMBER_OWN_CONTRACT_H
#define OWN_TEXT_STRUCTURE_MEMBER_OWN_CONTRACT_H
#include <cerastes.h>

struct widget;
struct handle {
  struct widget *in CERASTES_OWNING;
};
#endif
