import subprocess, os, sys, re, json
from pathlib import Path
M = Path("build/m4.5f3/s1/test-mutator/mut")
OUT = M / "manual"
env = dict(os.environ)
def src(name, new=False):
    base = Path("build/vpr") if new else M / "vpr"
    return base / "tests/annotations/negative" / f"{name}.c.c23.vpr"
# (id, bound, test, new?, [(line-must-contain, old, new)])
S = "p_s__0"
cases = [
 ("at-upper-empty", "_at: i < len", "seq_at_empty", False, [("assert !((0 < 0)", "(sq_len(sq_empty()) <= 0)", "(sq_len(sq_empty()) < 0)")]),
 ("at-upper-weakpre", "_at: i < len", "seq_at_weak_pre", False, [("assert (((p_i__1 <= sq_len", "(sq_len(p_s__0) <= p_i__1)", "(sq_len(p_s__0) < p_i__1)")]),
 ("at-lower-minus1", "_at: 0 <= i", "seq_at_minus_one", True, [("assert ((((((((((-1) <= p_i__1)", "(p_i__1 < 0)", "(p_i__1 < (-1))")]),
 ("at-lower-control", "_at: 0 <= i (control: twin not exact)", "seq_at_negative", False, [("assert ((((((p_i__1 < 5)", "(p_i__1 < 0)", "(p_i__1 < (-1))")]),
 ("take-upper-onepast", "_take: n <= len", "seq_take_one_past", True, [("(sq_len(p_s__0) < p_n__1)", "(sq_len(p_s__0) < p_n__1)", "((sq_len(p_s__0) + 1) < p_n__1)")]),
 ("take-upper-control", "_take: n <= len (control: twin not exact)", "seq_take_past_len", False, [("assert (((p_n__1 <= sq_len(sq_cat", "(sq_len(p_s__0) < p_n__1)", "((sq_len(p_s__0) + 1) < p_n__1)")]),
 ("take-lower-minus1", "_take: 0 <= n", "seq_take_minus_one", True, [("(sq_len(p_s__0) < p_n__1)", "(p_n__1 < 0)", "(p_n__1 < (-1))")]),
 ("take-lower-control", "_take: 0 <= n (control)", "seq_take_negative", False, [("assert ((((((p_n__1 < 5)", "(p_n__1 < 0)", "(p_n__1 < (-1))")]),
 ("drop-upper-onepast", "_drop: n <= len", "seq_drop_one_past", True, [("(sq_len(p_s__0) < p_n__1)", "(sq_len(p_s__0) < p_n__1)", "((sq_len(p_s__0) + 1) < p_n__1)")]),
 ("drop-upper-control", "_drop: n <= len (control)", "seq_drop_past_len", False, [("assert (((p_n__1 <= sq_len(sq_cat", "(sq_len(p_s__0) < p_n__1)", "((sq_len(p_s__0) + 1) < p_n__1)")]),
 ("drop-lower-minus1", "_drop: 0 <= n", "seq_drop_minus_one", True, [("(sq_len(p_s__0) < p_n__1)", "(p_n__1 < 0)", "(p_n__1 < (-1))")]),
 ("drop-lower-control", "_drop: 0 <= n (control)", "seq_drop_negative", False, [("assert ((((((p_n__1 < 5)", "(p_n__1 < 0)", "(p_n__1 < (-1))")]),
]
def of_cases(test, new, lo, hi, val, newlo, newhi, tag, bound):
    row_old = f"assert !(({val} < {lo}) || ({hi} < {val}))"
    out = []
    # conversion row only
    if newhi != hi:
        row_new = f"assert !(({val} < {lo}) || ({newhi} < {val}))"
    else:
        row_new = f"assert !(({val} < {newlo}) || ({hi} < {val}))"
    out.append((f"{tag}-row", bound + " (conversion row only)", test, new, [("assert !((", row_old, row_new)]))
    # the row and every sq_in of the element range
    edits = [("assert !((", row_old, row_new)]
    for key in ("ensures sq_in(", "requires sq_in("):
        edits.append((key, f", {lo}, {hi})", f", {newlo}, {newhi})"))
    out.append((f"{tag}-all", bound + " (row and the element range)", test, new, edits))
    return out
cases += of_cases("seq_of_out_of_range", False, "(-128)", "127", "128", "(-128)", "128", "of-s8-upper", "_of(signed char): <= 127")
cases += of_cases("seq_of_below_limit", True, "(-128)", "127", "(-129)", "(-129)", "127", "of-s8-lower", "_of(signed char): >= -128")
cases += of_cases("seq_of_unsigned_negative", False, "0", "255", "(-1)", "(-1)", "255", "of-u8-lower", "_of(unsigned char): >= 0")
cases += of_cases("seq_of_unsigned_above_limit", True, "0", "255", "256", "0", "256", "of-u8-upper", "_of(unsigned char): <= 255")
cases.append(("len-upper-control", "len fits size_t: len <= SIZE_MAX (unbounded twin, control)", "seq_len_return_unbounded", False,
              [("assert !((sq_len(p_s__0) < 0)", "(18446744073709551615 < sq_len(p_s__0))", "(18446744073709551616 < sq_len(p_s__0))")]))
def silicon(path):
    cmd = [env["CERASTES_JAVA"], "-XX:TieredStopAtLevel=1", "-XX:+UseSerialGC", "-Xss128m", "-jar", env["SILICON_JAR"], "--z3Exe", env["Z3_EXE"],
           "--numberOfErrorsToReport", "0", "--numberOfParallelVerifiers", "1", str(path)]
    p = subprocess.run(cmd, capture_output=True, text=True, timeout=300)
    return p.stdout + p.stderr
def run(c):
    cid, bound, test, new, edits = c
    p = src(test, new)
    lines = p.read_text().split("\n")
    for must, old, newt in edits:
        hit = [i for i, l in enumerate(lines) if must in l and old in l]
        if not hit:
            return cid, bound, test, "EDIT NOT APPLIED: " + must
        for i in hit:
            lines[i] = lines[i].replace(old, newt, 1)
    q = OUT / f"w_{cid}_{test}.vpr"
    q.write_text("\n".join(lines))
    base = silicon(p)
    res = silicon(q)
    def verdict(t):
        if "finished verification successfully" in t: return "VERIFIES"
        errs = re.findall(r"\[\d+\] ([^\n(]*)", t)
        return "errors: " + " | ".join(e.strip()[:70] for e in errs)
    return cid, bound, test, verdict(base), verdict(res), str(q)
if __name__ == "__main__":
    from concurrent.futures import ThreadPoolExecutor
    sel = sys.argv[1:]
    cs = [c for c in cases if not sel or c[0] in sel]
    with ThreadPoolExecutor(4) as ex:
        rs = list(ex.map(run, cs))
    with open(OUT / "results-15c.json", "w") as f: json.dump(rs, f, indent=1)
    for r in rs: print(r)
