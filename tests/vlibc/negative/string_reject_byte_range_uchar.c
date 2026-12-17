// expect: rejected cerastes-byte_range @ L13
// mode: c23, c++20
// twin: tests/vlibc/string_memset_sites.c
// Pins: 0075 item 12 (home M8): `memset` of an `unsigned char` array: only plain `char` is a byte range (`byte_range` at the call)
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: byte_range at the call [the tag byte_range is in src/backend/diagnostics.def (the encoder design, section 6); the line is the call]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

void bad_fill(void)
{
  unsigned char u[4];
  memset(u, 0, 4);  // <- here
}
