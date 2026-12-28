// expect: rejected cerastes-unsupported_type @ L11
// mode: c++20
// twin: tests/memory/sizeof_string.c
// Pins: `sizeof` of a raw string literal stays refused
// Pre-registered from record 0078 item 8 (Part Z), before any run
#include <cerastes.h>
#include <cstddef>

int raw(void)
{
  return (int)sizeof(R"(abc)");  // <- here
}

int main(void)
{
  return 0;
}
