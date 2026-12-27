#ifndef OWN_TEXT_REDECLARED_NODISCARD_H
#define OWN_TEXT_REDECLARED_NODISCARD_H
#include <cerastes.h>

[[nodiscard]] int step_up(int n)
    CERASTES_REQUIRES(0 <= n && n < 100)
    CERASTES_ENSURES(r, r == n + 1);

__attribute__((warn_unused_result)) int step_down(int n)
    CERASTES_REQUIRES(0 < n && n <= 100)
    CERASTES_ENSURES(r, r == n - 1);
#endif
