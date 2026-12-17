// expect: rejected cerastes-annotation_reserved_library @ tests/vlibc/negative/user_tree/src/string.c:L10
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_src.c
// Pins: 0075 item 15 (design 1.3): a user HEADER named `string.c` (here the test file of user_tree/src/string.c, included by a user file) is not a vlibc source either: the definition in it is refused as a user's, reported at the definition in the header
// Pre-registered from record 0075 item 15 (design build/m4.6/s3/part-v2-encoder.md) and probed without Silicon on frozen/v2p (the regeneration hook, 2026-12-16): Audit V2 (build/m4.6/s3/auditor-v2/report.md section 3, `own_header.c`)
#include "user_tree/src/string.c"
