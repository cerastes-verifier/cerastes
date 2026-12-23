// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 Consequences, question 729: the owner is not escaped, so the declared-only functions carry no atom of `st` and take its address under `owns`, `reads` and as a member's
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

static int api(void)
{
  static struct state st;
  init_state(&st);
  look(&st);
  init_int(&st.a);
  return st.a < 0;
}

int main(void)
{
  return api();
}
