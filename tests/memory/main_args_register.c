// expect: verified
// expect: native-ok
// mode: c23
// c-only: `register` on a parameter is ill-formed in C++17 and later
// Pins: 0075 item 17 (Audit M0 note 3, go-m item 4): `register` on both parameters is the entry (no semantic effect); c23 only, `register` is removed from C++17
// Pre-registered from record 0075 item 17 (Part M), before any run: verifies in c23
#include <cerastes.h>
#include <stddef.h>

int main(register int argc, register char **argv)
{
  CERASTES_CHECK(argc >= 0 && argv[argc] == NULL);
  return argv[argc] != NULL;
}
