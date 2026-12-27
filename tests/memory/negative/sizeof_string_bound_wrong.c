// expect: error out-of-bounds @ L16
// mode: c23, c++20
// twin: tests/memory/sizeof_string.c
// Pins: an array bound of `sizeof` a string: the index at the bound is out of range
// Pre-registered from record 0078 item 8 (Part Z), before any run
#include <cerastes.h>
#include <stddef.h>

#define NAME "hello"

static char buf[sizeof NAME];

int at(int i)
    CERASTES_REQUIRES(cerastes_reads(buf) && 0 <= i && i <= 6)
{
  return buf[i];  // <- here
}

int main(void)
{
  return 0;
}
