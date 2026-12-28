#ifndef OWN_TEXT_BODY_END_H
#define OWN_TEXT_BODY_END_H
#include <cerastes.h>

int cap(void)
    CERASTES_ENSURES(r, r == 3);

static inline int own_text_one(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
#endif
