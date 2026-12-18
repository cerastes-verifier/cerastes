// expect: rejected cerastes-unsupported_expression @ L10
// mode: c23
// c-only: the front end reads #embed in C23 mode only
// twin: tests/memory/lit_ptr_local_init.c
// Pins: `#embed` alone in the braces of a global array initializer: the bytes of an #embed are a file's of the machine that verifies (here tests/memory/headers/lit_embed_data.bin, named "../headers/lit_embed_data.bin" from tests/memory/negative/), which a proof must not state (Audit A's B1); a braced initializer around it reached Viper on frozen/c1 (Audit C1's B2: `s[0] == <first byte of /etc/hostname>` verified). Refused (M8, record 0075 item 10 (h)) at the directive's line, tag unsupported_expression (src/backend/annotation_checks.cpp, check_preprocessor_operators). The data file is `tests/memory/headers/lit_embed_data.bin` (the three bytes `abc`, no newline)
// Pre-registered from record 0075 item 10 (h) (Audit C1's k/em5.c, em8.c) (Part C1), before any run: rejected cerastes-unsupported_expression at the marked line, the directive's (UNCERTAIN: whether the encoder adds a second diagnostic at the initializer; on frozen/c1 the file verifies or is refused with another text, so the first run is on frozen/c1b)
#include <cerastes.h>
#include <stddef.h>
char s[] = {
#embed "../headers/lit_embed_data.bin"  // <- here
};

int main(void)
{
  CERASTES_CHECK(s[0] == 97);
  return 0;
}
