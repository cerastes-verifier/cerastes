// expect: error check @ L22
// mode: c23, c++20
// twin: tests/memory/str_read_atom_framing.c
// Pins: 0075 item 5: after clobber writes b[0], the caller claims b[0] kept its old value
// Pre-registered from record 0075 item 5 (Part B), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>

void clobber(const char *s, char *t)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_owns_range(t, 4))
    CERASTES_ENSURES(cerastes_string(s) && cerastes_owns_range(t, 4) && t[0] == 'x')
{
  (void)s;
  t[0] = 'x';
}

void use_wrong(void)
{
  char a[4] = "abc";
  char b[4] = "def";
  clobber(a, b);
  CERASTES_CHECK(b[0] == 'd');  // <- here
}
