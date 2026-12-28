// Read by the noexcept_operand_* tests (record 0011, amendment of 2026-12-28, (7)): the overload that a pointer's exception
// specification picks.
#ifndef NOEXCEPT_PICK_H
#define NOEXCEPT_PICK_H
#include <cerastes.h>
inline int pick(int (*)(const char *))
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
inline int pick(int (*)(const char *) noexcept)
    CERASTES_ENSURES(r, r == 2)
{
  return 2;
}
#endif
