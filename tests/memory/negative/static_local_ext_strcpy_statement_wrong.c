// expect: error check @ L23
// mode: c23, c++20
// twin: tests/memory/static_local_ext_strcpy_statement.c
// Pins: the twin of static_local_ext_strcpy_statement: the array holds what `strcpy` copied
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
  CERASTES_CHECK(s[0] == 'b');
  return s[1];
}
