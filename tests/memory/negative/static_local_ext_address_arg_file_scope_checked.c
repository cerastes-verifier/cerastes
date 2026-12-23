// expect: error check @ L34
// mode: c23, c++20
// twin: tests/memory/static_local_ext_address_arg_file_scope.c
// Pins: record 0076 Consequences: the declared-only function that owns the object may have changed it
#include <cerastes.h>
#include <stddef.h>

struct state
{
  int a;
  int b;
};

void init_state(struct state* p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p));

void look(const struct state* p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p));

void init_int(int* p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p));

static struct state st;

int api(void)
    CERASTES_REQUIRES(cerastes_owns(st))
    CERASTES_ENSURES(cerastes_owns(st))
{
  st.a = 0;
  init_state(&st);
  CERASTES_CHECK(st.a == 0);  // <- here
  look(&st);
  init_int(&st.a);
  return st.a < 0;
}
