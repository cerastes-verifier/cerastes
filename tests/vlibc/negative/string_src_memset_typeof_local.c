// expect: rejected cerastes-unsupported_type @ L15
// expect: frontend-warning declared_but_not_referenced @ L15
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_src.c
// verify-options: --cerastes_verify_selftest=vlibc_source_fixture
// Pins: 0075 item 15 (design 2.5 (iii); audit M2 S1): a local declaration `typeof(__s) q;` (q never read) in a definition's body names the `void *` parameter __s, and is refused `byte_range` like every other mention of it (the type search is positive identification too); the invariant names no pointer, so this is the only cause
// Pre-registered from audit M2's S1 (internal/pending/m4.6/s3/auditor-m2-report.md) in session 4 (test-mutator-v2, 2026-12-17; no Silicon, the regeneration hook only): PRE-REGISTERED, fails today by design: on frozen/s3end the form is refused earlier under another category (cerastes-unsupported_type at L15: a `void *` local; the audit saw no node of this form reach the byte-parameter search); the refusal comes with edg-backend-v2c's fix (byte_param_in_type answering "named" for the kinds that hold other types). If the first run on frozen/v2c shows a second error at the same line, or another category first, the expect line is corrected under question 160 with the reason written here || Expect corrected after the first run on frozen/v2d (2026-12-17, question 160): was `rejected cerastes-byte_range @ L15`; v2d refuses the same declaration at the same line, the form is refused before the byte-parameter search by the older rule (`unsupported_type`: a `void *` local); the earlier refusal stands (fail closed); the #177-D warning line is unchanged. The declaration call site of the type search is pinned by string_src_memset_typeof_cast_local.c
#include <vlibc/string.h>
#include <stddef.h>

void* vlibc_memset(void* __s, int __c, size_t __n)
{
    char* s = (char*)__s;
    typeof(__s) q;  // <- here
    size_t i = 0U;

    CERASTES_INVARIANT(i <= __n)
    CERASTES_DECREASES(__n - i)
    while (i < __n)
    {
        s[i] = 0;
        ++i;
    }

    (void)__c;
    return __s;
}
