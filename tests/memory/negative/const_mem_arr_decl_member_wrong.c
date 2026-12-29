// expect: error postcondition @ L22
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_decl_member.c
// Pins: a result that is not the element read
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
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
    CERASTES_ENSURES(r, cerastes_reads(*s) && r == s->stock[1].id)
{
  return s->stock[0].id;  // <- here
}
