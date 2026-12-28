// expect: rejected cerastes-unsupported_type @ L14
// expect: rejected cerastes-unsupported_type @ L19
// mode: c23, c++20
// twin: tests/memory/sizeof_string.c
// Pins: `sizeof` of `__func__` and of `&"abc"` stays refused
// Pre-registered from record 0078 item 8 (Part Z), before any run
#include <cerastes.h>
#include <stddef.h>



int name(void)
{
  return (int)sizeof(__func__);  // <- here
}

int address(void)
{
  return (int)sizeof(&"abc");  // <- here
}

int main(void)
{
  return 0;
}
