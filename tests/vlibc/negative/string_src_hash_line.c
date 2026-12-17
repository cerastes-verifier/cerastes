// expect: rejected cerastes-line_directive_in_verify @ L12
// expect: rejected cerastes-annotation_reserved_library @ third_party/vlibc/src/string.c:L1
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_src.c
// Pins: 0075 item 15 (design 1.3): a `#line` naming vlibc's `src/string.c` does not make a user file a vlibc source: the path rule reads the physical file (never a `#line` name), so the definition is still refused as a user's own (reported under the name the directive gave it), and the directive itself is refused in every verified file
// Pre-registered from record 0075 item 15 (design build/m4.6/s3/part-v2-encoder.md) and probed without Silicon on frozen/v2p (the regeneration hook, 2026-12-16): the two errors, the second under the file name the `#line` gave
#include <vlibc/string.h>
#include <stddef.h>

// the same file as tests/vlibc/negative/string_src_user_strlen.c, with a #line before the definition
#line 1 "third_party/vlibc/src/string.c"
size_t vlibc_strlen(const char* __s)
{
    size_t i = 0U;

    // i <= strlen(s) (no s[k] with k < i is zero)
    CERASTES_INVARIANT(i <= cerastes_strlen(__s))
    CERASTES_DECREASES(cerastes_strlen(__s) - i)
    while (__s[i] != '\0')
    {
        ++i;
    }

    return i;
}
