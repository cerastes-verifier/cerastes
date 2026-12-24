// expect: rejected cerastes-unsupported_declaration @ L21
// expect: rejected cerastes-unsupported_declaration @ L39
// mode: c23, c++20
// Pins: record 0076 item 19 (question 738, the owner's 804): beside the handed-out locals `s` of `where` (a function pointer) and `s` of `hold` (a structure) the declared-only `lookup` and `fetch` return outputs of other types; a function of another file may keep either address and return it as such a type through a `void *`, so both locals are refused at their declarations
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
// Pre-registered before Part S's code (session 6): the expectation changed from `verified` (question 804)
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
  static int (*s)(int);  // <- here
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
  static struct mine s;  // <- here
  return &s;
}

int use(void)
{
  wide_fn **p = lookup();
  struct other *q = fetch();
  return *p != NULL && q->cb != NULL;
}
