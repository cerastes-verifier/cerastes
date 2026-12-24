// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 19 (question 828): a routine of vlibc keeps nothing, and `strcpy` as a whole expression statement drops the address it returns, so the `static` array stays beside a declared-only function with an output
// Pre-registered from record 0076 item 19 as Part S2 rewrites it, before its code; an outcome is a prediction
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

char* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int first(void)
{
  char* g = get();
  return *g;
}

int use(void)
{
  static char s[4];
  strcpy(s, "a");
  CERASTES_CHECK(s[0] == 'a');
  return s[1];
}
