// expect: rejected cerastes-unsupported_expression @ L13
// mode: c23
// c-only: the front end reads #embed in C23 mode only
// twin: tests/memory/lit_ptr_local_init.c
// Pins: `#embed` with limit(1) after another element and before a zero, in a local array (the em8 shape that verified a machine fact on frozen/c1): the bytes of an #embed are a file's of the machine that verifies (here tests/memory/headers/lit_embed_data.bin, named "../headers/lit_embed_data.bin" from tests/memory/negative/), which a proof must not state (Audit A's B1); a braced initializer around it reached Viper on frozen/c1 (Audit C1's B2: `s[0] == <first byte of /etc/hostname>` verified). Refused (M8, record 0075 item 10 (h)) at the directive's line, tag unsupported_expression (src/backend/annotation_checks.cpp, check_preprocessor_operators). The data file is `tests/memory/headers/lit_embed_data.bin` (the three bytes `abc`, no newline)
// Pre-registered from record 0075 item 10 (h) (Audit C1's k/em8.c) (Part C1), before any run: rejected cerastes-unsupported_expression at the marked line, the directive's (UNCERTAIN: whether the encoder adds a second diagnostic at the initializer; on frozen/c1 the file verifies or is refused with another text, so the first run is on frozen/c1b)
#include <cerastes.h>
#include <stddef.h>
int f(void)
{
  char s[] = {
    'x',
#embed "../headers/lit_embed_data.bin" limit(1)  // <- here
    , 0 };
  CERASTES_CHECK(s[1] == 97);
  return s[0];
}
