// expect: error permission @ L29
// mode: c23, c++20
// twin: tests/memory/static_local_ext_address_arg_internal.c
// Pins: record 0076 Consequences, question 729: the address of a `static` local of an exported function cannot be passed under `owns` to a declared-only function, which holds the local's atom too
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

int api(void)
{
  static struct state st;
  init_state(&st);  // <- here
  return st.a < 0;
}

int main(void)
{
  return api();
}
