// expect: error permission @ L20
// mode: c23, c++20
// twin: tests/memory/str_read_atom_framing.c
// Pins: 0075 item 5 (Audit B): the same array is passed as the read string and as the owned range: a share and the whole permission cannot both be lent
// Pre-registered from record 0075 item 5 (Part B), before any run: permission at the marked line
#include <cerastes.h>
#include <stddef.h>

void clobber(const char *s, char *t)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_owns_range(t, 4))
    CERASTES_ENSURES(cerastes_string(s) && cerastes_owns_range(t, 4))
{
  (void)s;
  t[0] = 'x';
}

void use_alias(void)
{
  char a[4] = "abc";
  clobber(a, a);  // <- here
}
