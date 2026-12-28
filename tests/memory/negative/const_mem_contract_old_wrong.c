// expect: error check @ L38
// mode: c23, c++20
// twin: tests/memory/const_mem_contract_old.c
// Pins: the value the `ensures` kept is the old one
// Pre-registered from record 0078 item 10 (Part M), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

// Another unit defines them.
void touch(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->id == cerastes_old(p->id));
int get(const struct item *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == p->id);

typedef void setter(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_old(p->id) == p->id);

void use(setter *f, struct item *p)
    CERASTES_REQUIRES(f != NULL && cerastes_owns(*p) && p->id == 1)
    CERASTES_ENSURES(cerastes_owns(*p) && p->id == 1)
{
  f(p);
}

int main(void)
{
  struct item a = {1, 2};
  touch(&a);
  int r = get(&a);
  CERASTES_CHECK(a.id == 2 && r == 1);  // <- here
  (void)r;
  return 0;  // end
}
