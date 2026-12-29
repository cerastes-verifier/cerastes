// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a local array of structures with a `const` member that is not `const`, declared and read (question 1546; was negative/const_mem_reject_array_local.c)
// Retired by the plan's rule: it verified in every mode it lists on the first build that has the form (record 0078 item 10, clarified in session 6)
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

int f(void)
{
  struct item a[2] = {{1, 2}, {3, 4}};
  return a[0].id;
}
