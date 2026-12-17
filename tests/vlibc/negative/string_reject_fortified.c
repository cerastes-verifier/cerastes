// expect: rejected cerastes-annotation_reserved_library @ third_party/vlibc/include/vlibc/string.h:L57
// expect: rejected cerastes-annotation_reserved_library @ third_party/vlibc/include/vlibc/string.h:L60
// mode: c23, c++20; platform: linux
// twin: tests/vlibc/string_memcpy_port.c
// Pins: 0075 item 14 (P93 (b), fortification): a program that defines `_FORTIFY_SOURCE` and `__OPTIMIZE__` itself before <string.h> gets glibc's fortified inline bodies for `memcpy` and `memset`; the shim's contracts then sit beside a body, and the refusal is fail-closed but EARLIER than the record's text says: `annotation_reserved_library` at the two shim declarations (header lines 57 and 60 at vlibc fd179cd, "a contract ... beside another source of contract or a body"), not `call_without_contract` at a call. (macOS's <secure/_string.h> differs, hence platform: linux.)
// Pre-registered from record 0075 items 12 to 15 (Part V1) and probed without Silicon on frozen/v1-vlibc (the regeneration hook, 2026-12-16): the tag and the line are those the probe printed (the two header lines; the harness names a header by its repository-relative path, so this test passes only once third_party/vlibc is the clone's commit)
#define _FORTIFY_SOURCE 2
#define __OPTIMIZE__ 1
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

void copy(void)
{
  char a[8] = "abc";
  char b[8];
  memcpy(b, a, 8);
  CERASTES_CHECK(b[0] == 'a');
}
