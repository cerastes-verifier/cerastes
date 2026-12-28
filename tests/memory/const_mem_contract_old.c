// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: bodiless functions and a contract type keep a `const` member with `L == cerastes_old(L)`; a `reads` contract reads it as its own word
// Pre-registered from record 0078 item 10 (Part M), before any run: verified in both modes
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
  CERASTES_CHECK(a.id == 1 && r == 1);
  (void)r;
  return 0;  // end
}
