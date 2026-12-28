// expect: rejected cerastes-unsupported_type @ L16
// expect: rejected cerastes-unsupported_type @ L21
// expect: rejected cerastes-unsupported_type @ L26
// expect: rejected cerastes-unsupported_type @ L31
// expect: rejected cerastes-unsupported_type @ L36
// expect: rejected cerastes-unsupported_type @ L41
// mode: c23, c++20
// twin: tests/memory/sizeof_string.c
// Pins: `sizeof` of a literal with a prefix (L, u, U, u8) and of `__FILE__` and `__DATE__` stays refused: the front end's literal is not the written text
// Pre-registered from record 0078 item 8 (Part Z), before any run
#include <cerastes.h>
#include <stddef.h>

int wide(void)
{
  return (int)sizeof(L"abc");  // <- here
}

int u16(void)
{
  return (int)sizeof(u"abc");  // <- here
}

int u32(void)
{
  return (int)sizeof(U"abc");  // <- here
}

int u8(void)
{
  return (int)sizeof(u8"abc");  // <- here
}

int file(void)
{
  return (int)sizeof(__FILE__);  // <- here
}

int date(void)
{
  return (int)sizeof(__DATE__);  // <- here
}

int main(void)
{
  return 0;
}
