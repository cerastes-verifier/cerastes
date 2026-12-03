// expect: error postcondition @ L20
// expect: error out-of-bounds @ L27
// mode: c23, c++20
// twin: tests/memory/ptr_step_struct.c
// Pins: 0065 item 6 (audit round B, finding 5 (f)): the twin of ptr_step_struct.c: the stepped structure pointer reads the second element, so a postcondition that claims the first element's y fails (postcondition at the return); p += 3 over two elements steps past one past the end (out-of-bounds at the update, 'forms p + 3 beyond one past the end of the object p points into')
// Pre-registered from the auditor's probe sp_step.c (w and beyond, both modes), before any run on the recomposed joined build
#include <cerastes.h>

struct P {
  int x;
  int y;
};

int step_wrong(void)
    CERASTES_ENSURES(r, r == 2)
{
  struct P v[2] = {{1, 2}, {3, 4}};
  struct P *p = v;
  p++;
  return p->y;
}

int beyond(void)
{
  struct P v[2] = {{1, 2}, {3, 4}};
  struct P *p = v;
  p += 3;
  return 0;
}
