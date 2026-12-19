// expect: rejected cerastes-unsupported_declaration @ L9
// mode: c23, c++20
// twin: tests/memory/main_args_count.c
// Pins: 0075 item 17 (edg-backend-m2 probe e10_owning_fn.c; home M8): a cerastes marker on the FUNCTION main (`CERASTES_OWNING int main(int argc, char **argv)`: an owning result of main with arguments), refused at the declaration with its own text (an annotation on the function "main"), as a marker on a parameter is
// Pre-registered from record 0075 item 17 (Part M), before any run: rejected at the marked line, both modes (probed on frozen/m2, tag and line as registered)
#include <cerastes.h>
#include <stddef.h>

CERASTES_OWNING int main(int argc, char **argv)  // <- here
{
  return argc - argc + (argv[argc] != NULL);
}
