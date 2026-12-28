// expect: error check @ L45
// mode: c23, c++20
// twin: tests/memory/const_mem_contract_says.c
// Pins: a member that the contract does not restate is forgotten
// Pre-registered from record 0078 item 10 and question 1549, before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

struct outer {
  struct item in;
  const int tag;
  int m;
};

// Other units define them.
void touch(struct outer *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->in.id == cerastes_old(p->in.id) && p->tag == cerastes_old(p->tag));
void bump(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(p->count) && cerastes_reads(p->id))
    CERASTES_ENSURES(cerastes_owns(p->count) && cerastes_reads(p->id));

typedef void op(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(p->count))
    CERASTES_ENSURES(cerastes_owns(p->count));

void apply(op *f, struct item *p)
    CERASTES_REQUIRES(f != NULL && cerastes_owns(p->count))
    CERASTES_ENSURES(cerastes_owns(p->count))
{
  f(p);
}

int main(void)
{
  struct outer o = {{1, 2}, 3, 4};
  struct item a = {5, 6};
  touch(&o);
  bump(&a);
  CERASTES_CHECK(o.in.id == 1 && o.tag == 3 && o.m == 4);  // <- here
  return 0;  // end
}
