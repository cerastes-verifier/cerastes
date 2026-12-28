// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7 (S15, question 1532; was `negative/fnptr_const_tab_reject_struct.c`): a `const` array of structures that hold a callback is read-only storage, and a member is read from it
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

struct cmd
{
  int id;
  unop run;
};

static struct cmd const cmds[2] = {{1, inc}, {2, dec}};

int use(void)
{
  return cmds[0].id;
}
