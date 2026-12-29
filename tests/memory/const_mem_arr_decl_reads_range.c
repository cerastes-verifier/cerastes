// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: `cerastes_reads_range` over elements with a `const` member, in a function with a body (question 1546; was negative/const_mem_reject_array_reads_range.c)
// Retired by the plan's rule: it verified in every mode it lists on the first build that has the form (record 0078 item 10, clarified in session 6)
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

void f(const struct item *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2))
    CERASTES_ENSURES(cerastes_reads_range(p, 2))
{
  (void)p;
}
