#ifndef OWN_TEXT_NAMESPACE_END_H
#define OWN_TEXT_NAMESPACE_END_H
#include <cerastes.h>

int cap(void)
    CERASTES_ENSURES(r, r == 3);

namespace own_text_ns {
inline constexpr int one = 1;
}
#endif
