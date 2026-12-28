#!/usr/bin/env python3
"""Job (2): the names that ordinary programs use although the copies differ: their spelling through `#` in each reader after
the header that declares them.  -> work/ordinary.tsv: name, header, lang, pair, front end's spelling, compiler's spelling."""
import concurrent.futures, re, sys
from common import *

CASES = {
    "limits.h": """INT_MAX INT_MIN UINT_MAX LONG_MAX LONG_MIN ULONG_MAX LLONG_MAX LLONG_MIN ULLONG_MAX SHRT_MAX SHRT_MIN
USHRT_MAX CHAR_MAX CHAR_MIN SCHAR_MAX SCHAR_MIN UCHAR_MAX CHAR_BIT MB_LEN_MAX BOOL_WIDTH INT_WIDTH LONG_WIDTH CHAR_WIDTH""",
    "stdint.h": """INT8_MAX INT16_MAX INT32_MAX INT64_MAX INT8_MIN INT32_MIN INT64_MIN UINT8_MAX UINT16_MAX UINT32_MAX UINT64_MAX
SIZE_MAX PTRDIFF_MAX INTPTR_MAX UINTPTR_MAX INTMAX_MAX UINTMAX_MAX WCHAR_MAX WCHAR_MIN WINT_MAX SIG_ATOMIC_MAX INT32_WIDTH
INT_LEAST32_MAX INT_FAST32_MAX INT_FAST16_MAX INT32_C(5) UINT32_C(5) INT64_C(5) UINT64_C(5) INTMAX_C(5) INT8_C(5) UINT8_C(5)""",
    "stddef.h": "NULL offsetof(cerastes_s,m) unreachable()",
    "stdarg.h": "va_start(ap,n) va_arg(ap,int) va_end(ap) va_copy(a,b)",
    "float.h": """FLT_MAX FLT_MIN FLT_EPSILON DBL_MAX DBL_MIN DBL_EPSILON LDBL_MAX LDBL_EPSILON FLT_DIG DBL_DIG DBL_MANT_DIG
FLT_ROUNDS FLT_EVAL_METHOD FLT_RADIX DECIMAL_DIG FLT_TRUE_MIN DBL_TRUE_MIN""",
    "stdbool.h": "true false bool __bool_true_false_are_defined",
    "stdatomic.h": "ATOMIC_INT_LOCK_FREE ATOMIC_CHAR8_T_LOCK_FREE ATOMIC_BOOL_LOCK_FREE ATOMIC_POINTER_LOCK_FREE",
    "assert.h": "assert(x) static_assert",
    "stdlib.h": "EXIT_SUCCESS EXIT_FAILURE RAND_MAX MB_CUR_MAX NULL",
    "stdio.h": "EOF BUFSIZ NULL SEEK_SET FILENAME_MAX",
    "errno.h": "errno EDOM",
    "math.h": "NAN INFINITY HUGE_VAL FP_NAN M_PI isnan(x) isinf(x) signbit(x)",
    "stdalign.h": "alignof alignas __alignof_is_defined",
    "stdnoreturn.h": "noreturn __noreturn_is_defined",
}


def one(job):
    reader, (lang, fam, argv), header, expr = job
    src = WORK / "src" / f"ord-{reader}-{header.replace('/', '_')}-{abs(hash(expr))}.{'c' if lang == 'c' else 'cpp'}"
    src.write_text(f"#include <{header}>\n#define CERASTES_S(...) #__VA_ARGS__\n#define CERASTES_X(...) CERASTES_S(__VA_ARGS__)\n"
                   f"cerastesQ CERASTES_X({expr}) cerastesQ\n")
    r = run([*argv, "-E", str(src)] if fam == "fe" else [*argv, "-E", "-P", str(src)])
    body = "\n".join(x for x in r.stdout.split("\n") if not x.startswith("#"))
    m = re.search(r'cerastesQ\s*("(?:\\.|[^"\\])*")\s*cerastesQ', body, re.S)
    src.unlink()
    return reader, header, expr, m.group(1) if m else "<none>"


def main():
    rs = readers()
    jobs = []
    for header, names in CASES.items():
        for reader, spec in rs.items():
            h = header
            if spec[0] == "cpp" and header in ("stdbool.h",):
                h = header
            for expr in names.split():
                jobs.append((reader, spec, h, expr))
    res = {}
    with concurrent.futures.ThreadPoolExecutor(max_workers=3) as pool:
        for reader, header, expr, s in pool.map(one, jobs):
            res[(header, expr, reader)] = s
    with open(WORK / "ordinary.tsv", "w") as f:
        for header, names in CASES.items():
            for expr in names.split():
                for fe, cc in PAIRS:
                    a, b = res[(header, expr, fe)], res[(header, expr, cc)]
                    f.write(f"{expr}\t{header}\t{fe}\t{cc}\t{a}\t{b}\t{'same' if a == b else 'DIFF'}\n")
    print("done", len(jobs))


if __name__ == "__main__":
    main()
