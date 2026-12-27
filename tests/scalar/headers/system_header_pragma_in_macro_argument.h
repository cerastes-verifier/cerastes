#include <cerastes.h>
#define PASS_THROUGH(x) x
PASS_THROUGH(
#pragma GCC system_header
)

static inline int after_argument_pragma(int x)
{
  return x;
}
