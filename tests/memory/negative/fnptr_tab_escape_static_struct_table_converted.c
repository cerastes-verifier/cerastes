// expect: error check @ L26
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_escape_static_struct_table.c
// Pins: R8 advisor (c): converted only by a global array of structures, the owner is escaped
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef void (*hook)(void);

void fire(void)
    CERASTES_ENSURES(true);

struct entry
{
  int id;
  hook run;
};

static void cb(void)
{
  static int n = 0;
  n = 1;
  fire();
  CERASTES_CHECK(n == 1);  // <- here
  if (n > 1)
  {
    n = 0;
  }
}

static struct entry entries[1] = {{1, cb}};

int main(void)
{
  entries[0].run();
  return 0;
}
