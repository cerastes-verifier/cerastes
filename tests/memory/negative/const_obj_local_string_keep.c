// expect: error lifetime @ L17
// mode: c23, c++20
// twin: tests/memory/const_obj_local_arrays.c
// Pins: a callee keeps a share of the last element of a frozen character array initialized from a string: the character arrays have their own freeze method
// Pre-registered from record 0078 item 2 (Part L), before any run of this file
#include <cerastes.h>
#include <stddef.h>

// Another unit defines it: it keeps the share it is given.
void keep(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

int use(void)
{
  const char s[] = "abc";
  keep(&s[3]);
  return 0;  // <- here
}
