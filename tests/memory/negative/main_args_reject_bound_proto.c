// expect: rejected cerastes-unsupported_declaration @ L10
// expect: rejected cerastes-array_parameter_mismatch @ L12
// mode: c23, c++20
// twin: tests/memory/main_args_count.c
// Pins: 0075 item 17 (edg-backend-m2 probe h01_lines.c; home M8): an array bound on the PROTOTYPE of main (`int main(int, char *[3]);`) is refused at the prototype's line; the definition `char **argv` also prints array_parameter_mismatch (the declarations give different bounds) at the definition's line: both are listed
// Pre-registered from record 0075 item 17 (Part M), before any run: two rejections, at the prototype and the definition, both modes (probed on frozen/m2)
#include <cerastes.h>
#include <stddef.h>

int main(int, char *[3]);  // <- here

int main(int argc, char **argv)  // <- here
{
  return argc - argc;
}
