// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 2: a `const` `owning` pointer local whose address is taken is frozen like any other cell: freed, returned by a function whose result owns its block, lent to an `owning` parameter and handed to a parameter whose contract takes the block over, and its address lent to readers before the free
// Pre-registered from record 0078 item 2 (Part L), before any run of the encoder gate
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

// Another unit defines it: it takes the block over.
void put(int *p)
    CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p));

// Another unit defines it: it owns the object for the call and gives it back.
void fill(int *p CERASTES_OWNING);

static int is_null(int *const *pp)
    CERASTES_REQUIRES(cerastes_reads(*pp) && (*pp == NULL || cerastes_live(*pp)))
    CERASTES_ENSURES(r, cerastes_reads(*pp) && (*pp == NULL || cerastes_live(*pp)) && r == (*pp == NULL))
{
  return *pp == NULL;
}

static int through(int *const *pp)
    CERASTES_REQUIRES(cerastes_reads(*pp) && *pp != NULL && cerastes_reads(**pp))
    CERASTES_ENSURES(r, cerastes_reads(*pp) && cerastes_reads(**pp) && r == **pp)
{
  return **pp;
}

void freed(void)
{
  CERASTES_OWNING int *const p = (int *)malloc(sizeof(int));
  (void)&p;
  if (p != NULL) {
    *p = 1;
    CERASTES_CHECK(*p == 1);
  }
  free(p);
}

CERASTES_OWNING int *returned(void)
{
  CERASTES_OWNING int *const p = (int *)malloc(sizeof(int));
  (void)&p;
  if (p != NULL) {
    *p = 2;
  }
  return p;
}

void handed(void)
{
  CERASTES_OWNING int *const p = (int *)malloc(sizeof(int));
  (void)&p;
  if (p != NULL) {
    *p = 3;
  }
  fill(p);
  put(p);
}

void lent(void)
{
  CERASTES_OWNING int *const p = (int *)malloc(sizeof(int));
  if (p != NULL) {
    *p = 4;
    int v = through(&p);
    CERASTES_CHECK(v == 4);
    (void)v;
  }
  int n = is_null(&p);
  CERASTES_CHECK(n == (p == NULL));
  (void)n;
  free(p);
}
