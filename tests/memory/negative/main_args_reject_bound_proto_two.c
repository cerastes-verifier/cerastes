// expect: rejected cerastes-unsupported_declaration @ L11
// expect: rejected cerastes-array_parameter_mismatch @ L13
// mode: c23, c++20
// twin: tests/memory/main_args_count.c
// Pins: 0075 item 17 (edg-backend-m2 probe h02_proto_other.c; home M8): two prototypes of main, the first `char *[]`, the second `char *[3]`: the bound is refused at the second prototype's line, and the definition prints array_parameter_mismatch at its own line
// Pre-registered from record 0075 item 17 (Part M), before any run: two rejections, at the second prototype and the definition, both modes (probed on frozen/m2)
#include <cerastes.h>
#include <stddef.h>

int main(int, char *[]);
int main(int, char *[3]);  // <- here

int main(int argc, char **argv)  // <- here
{
  return argc - argc;
}
