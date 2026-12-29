// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a member that is an array of such structures, read behind `cerastes_reads(*s)` (question 1546; was negative/const_mem_reject_array_member.c)
// Retired by the plan's rule: it verified in every mode it lists on the first build that has the form (record 0078 item 10, clarified in session 6)
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

struct shelf {
  struct item stock[2];
};

int f(const struct shelf *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
    CERASTES_ENSURES(cerastes_reads(*s))
{
  return s->stock[0].id;
}
