// expect: rejected cerastes-byte_range @ L15
// expect: frontend-warning declared_but_not_referenced @ L15
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_src.c
// verify-options: --cerastes_verify_selftest=vlibc_source_fixture
// Pins: 0075 item 15 (design 2.5 (iii); audit M2 S1): a local declaration `typeof((char*)__s) q;` (the type holds an expression that names the parameter; q never read) in a definition's body names the `void *` parameter __s, and is refused `byte_range` like every other mention of it (the type search is positive identification too); the invariant names no pointer, so this is the only cause
// Pre-registered from audit M2's S1 (internal/pending/m4.6/s3/auditor-m2-report.md) in session 4 (test-mutator-v2, 2026-12-17; no Silicon, the regeneration hook only): PRE-REGISTERED, fails today by design: on frozen/s3end the form is accepted by the encoder (exit 3 under the hook, to be confirmed: see below); the builder's probe (build/m4.6/s4/edg-backend-v2c/probes/v2c_probe_typeof_cast.c, report 2) shows frozen/v2c refusing it with byte_range at the declaration's line, from the new call site of the type search in the declaration code (`declaration()`: byte_param_in_type(v->type) after every other refusal of the declaration); the refusal comes with edg-backend-v2c's fix (byte_param_in_type answering "named" for the kinds that hold other types). If the first run on frozen/v2c shows a second error at the same line, or another category first, the expect line is corrected under question 160 with the reason written here
#include <vlibc/string.h>
#include <stddef.h>

void* vlibc_memset(void* __s, int __c, size_t __n)
{
    char* s = (char*)__s;
    typeof((char*)__s) q;  // <- here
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
