// expect: rejected cerastes-unsupported_expression @ L12
// mode: c23
// c-only: the front end reads #embed in C23 mode only
// twin: tests/memory/lit_ptr_local_init.c
// Pins: `%:embed` (the digraph spelling of #) with prefix, suffix and if_empty parameters, in a local array with a trailing element (the form without a second diagnostic on frozen/c1): the directive is found by its name, every form: the bytes of an #embed are a file's of the machine that verifies (here tests/memory/headers/lit_embed_data.bin, named "../headers/lit_embed_data.bin" from tests/memory/negative/), which a proof must not state (Audit A's B1); a braced initializer around it reached Viper on frozen/c1 (Audit C1's B2: `s[0] == <first byte of /etc/hostname>` verified). Refused (M8, record 0075 item 10 (h)) at the directive's line, tag unsupported_expression (src/backend/annotation_checks.cpp, check_preprocessor_operators). The data file is `tests/memory/headers/lit_embed_data.bin` (the three bytes `abc`, no newline)
// Pre-registered from record 0075 item 10 (h) (the digraph form of the patch's probe e3) (Part C1), before any run: rejected cerastes-unsupported_expression at the marked line, the directive's (UNCERTAIN: whether the encoder adds a second diagnostic at the initializer; on frozen/c1 the file verifies or is refused with another text, so the first run is on frozen/c1b)
#include <cerastes.h>
#include <stddef.h>
int f(void)
{
  char s[] = {
%:embed "../headers/lit_embed_data.bin" prefix(1,) suffix(,2) if_empty(0)  // <- here
    , 0 };
  CERASTES_CHECK(s[0] == 1);
  return s[0];
}
