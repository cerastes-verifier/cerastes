static inline int include_after_h(int x)
{
  return x;
}
# 1 "x.h" 1
static inline int include_after_mid_h(int x)
{
  return x;
}
# 10 "line_include_after.h" 2
#include "line_include_inner.h"

static inline int include_after_use_h(int x)
{
  return include_inner_h(x);
}
