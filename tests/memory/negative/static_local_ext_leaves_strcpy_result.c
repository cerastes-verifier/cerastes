// expect: rejected cerastes-unsupported_declaration @ L15
// mode: c23, c++20
// twin: tests/memory/static_local_ext_strcpy_statement.c
// Pins: record 0076 item 19 (question 828): the result of `strcpy`, which is its argument, is kept and returned, so the address of the `static` array leaves beside a declared-only function with an output. Its other file has `get` return the address that `where` gave, so `CERASTES_CHECK(s[0] == 3)` verified where the binary holds 5
// Pre-registered from record 0076 item 19 as Part S2 rewrites it, before its code; an outcome is a prediction
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

char* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

char* where(void)
{
  static char s[4];
  char* r = strcpy(s, "a");
  char* g = get();
  s[0] = 3;
  *g = 5;
  CERASTES_CHECK(s[0] == 3);
  return r;
}
