// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 Consequences, question 729, the way out: a file-scope variable's address goes to declared-only functions under `owns`, `reads` and as a member's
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
  look(&st);
  init_int(&st.a);
  return st.a < 0;
}
