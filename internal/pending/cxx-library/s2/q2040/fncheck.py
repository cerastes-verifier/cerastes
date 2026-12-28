#!/usr/bin/env python3
"""The public function-like macros whose text differs between the front end and a compiler (tgmath, stdbit, stdckdint,
comparison and atomic families, and the preprocessor helpers): their type and value on sample arguments, C23, by the same
two programs as eval.py.  -> stdout: per header, calls compared and the calls that differ."""
import pickle
from common import *
import eval as ev

TG1 = """acos acosh asin asinh atan atanh cbrt ceil cos cosh erf erfc exp exp2 expm1 fabs floor lgamma llrint llround log
log10 log1p log2 logb lrint lround nearbyint rint round sin sinh sqrt tan tanh tgamma trunc ilogb carg cimag conj cproj creal""".split()
TG2 = "atan2 copysign fdim fmax fmin fmod hypot nextafter nexttoward pow remainder".split()
ARGS = ["1.5f", "1.5", "1.5L", "2"]
STDC = """stdc_leading_zeros stdc_leading_ones stdc_trailing_zeros stdc_trailing_ones stdc_first_leading_zero
stdc_first_leading_one stdc_first_trailing_zero stdc_first_trailing_one stdc_count_zeros stdc_count_ones stdc_has_single_bit
stdc_bit_width stdc_bit_floor stdc_bit_ceil""".split()
UARGS = ["(unsigned char)5", "(unsigned short)5", "5U", "5UL", "5ULL"]


def calls():
    out = {}
    out["tgmath.h"] = [f"{f}({a})" for f in TG1 for a in ARGS] + [f"{f}({a}, {a})" for f in TG2 for a in ARGS] + \
        [f"fma({a}, {a}, {a})" for a in ARGS] + [f"ldexp({a}, 2)" for a in ARGS] + [f"scalbn({a}, 2)" for a in ARGS] + \
        [f"scalbln({a}, 2L)" for a in ARGS]
    out["math.h"] = [f"{f}(1.0, 2.0f)" for f in "isgreater isgreaterequal isless islessequal islessgreater isunordered iseqsig".split()] + \
        [f"{f}({a})" for f in "issignaling iscanonical".split() for a in ARGS[:3]]
    out["stdbit.h"] = [f"{f}({a})" for f in STDC for a in UARGS]
    out["stdckdint.h"] = [f"{f}(&cerastes_r, 1, 2)" for f in ("ckd_add", "ckd_sub", "ckd_mul")]
    return out


def main():
    rs = readers()
    (WORK / "eval" / "src").mkdir(parents=True, exist_ok=True)
    fe = rs["fe.c"]
    for cc in ("gcc16.c", "gcc15.c", "clang.c"):
        for header, exprs in calls().items():
            unit = (header, "")
            if header == "stdckdint.h":
                # an object the calls write to
                ev.unit_text_extra = "static int cerastes_r;\n"
            res, err = ev.compile_values(rs[cc], unit, exprs, f"fn-{cc}-{header}-v")
            rows = [(e, res[e][0], res[e][1]) for e in exprs if res[e][0]]
            verdicts, ferr = ev.fe_asserts(fe, unit, rows, f"fn-{cc}-{header}-a")
            bad = [(e, t, str(v)[:30], a[:80] if a else a, b[:80] if b else b) for e, t, v in rows
                   for a, b in [verdicts[e]] if (a not in (None, "ok")) or (b not in (None, "ok"))]
            print(cc, header, "calls", len(exprs), "compared", len(rows), "differ or unstated", len(bad), err or "", ferr or "")
            for x in bad[:12]:
                print("     ", x)


main()
