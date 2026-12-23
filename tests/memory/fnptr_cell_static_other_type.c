// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (C) (M8), question 736: other return types: C lets no file return the address of one as the other without a diagnostic, so both `static` locals are accepted (UNSURE: two structures with two tags are two types whatever their members)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef long wide_fn(int x);

typedef int unop(int x);

wide_fn **lookup(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

unop **where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int (*s)(int);
  return &s;
}

struct mine {
  int (*cb)(int);
};

struct other {
  long (*cb)(int);
};

struct other *fetch(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

struct mine *hold(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct mine s;
  return &s;
}

int use(void)
{
  wide_fn **p = lookup();
  struct other *q = fetch();
  return *p != NULL && q->cb != NULL;
}
