#!/usr/bin/env python3
"""Build fixtures: header comment + expect lines + body; run Silicon (tools/sil.sh); patch the expect lines from the errors; rerun to confirm.
usage: mkfix.py spec.py name ...   (spec.py defines FIX = {name: (body_text, description_lines)})"""
import re, subprocess, sys, os, runpy, time
root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
KIND = [("Postcondition of", "postcondition"), ("Precondition of", "precondition"), ("might not hold on entry", "invariant-entry"),
        ("might not be preserved", "invariant-preserved"), ("Method might not terminate", "termination"),
        ("Function might not terminate", "termination"), ("Assert might fail", "assert"), ("Fold might fail", "fold"),
        ("Unfold might fail", "unfold"), ("Exhale might fail", "exhale")]
def parse(out, hdr):
    errs = []
    for m in re.finditer(r"^  \[\d+\] (.*?) \((\S+)@(\d+)\.\d+--\d+\.\d+\)\s*$", out, re.M):
        txt, line = m.group(1), int(m.group(3))
        kind = next((k for t, k in KIND if t in txt), "other")
        errs.append((kind, line))
    return errs
def build(name, body, desc, expect, errs=None):
    exp = errs if errs is not None else None
    lines = []
    n_exp = 1 if expect == "verified" else len(exp)
    hdr_n = n_exp + len(desc)
    if expect == "verified":
        head = ["// expect: verified"]
    else:
        head = ["// expect: error %s:assertion.false @ L%d" % (k, l + hdr_n) for k, l in exp]
    text = "\n".join(head + ["// " + d for d in desc]) + "\n" + body
    return text, hdr_n
def run(name, body, desc, expect):
    p = os.path.join(root, "fixtures", name + ".vpr")
    if expect == "verified":
        text, _ = build(name, body, desc, "verified")
        open(p, "w").write(text)
        r = subprocess.run([os.path.join(root, "tools/sil.sh"), p], capture_output=True, text=True).stdout
        print(r.strip().split("\n")[0], "|", "OK" if "rc=0" in r else "UNEXPECTED")
        return
    # first pass: one placeholder expect line per error, unknown count -> run on the body alone with a 1-line header
    tmp = os.path.join(root, "fixtures", name + ".vpr")
    open(tmp, "w").write("// expect: verified\n" + "\n".join("// " + d for d in desc) + "\n" + body)
    h0 = 1 + len(desc)
    subprocess.run([os.path.join(root, "tools/sil.sh"), tmp], capture_output=True, text=True)
    out = open(tmp[:-4] + ".out").read()
    errs = parse(out, h0)
    errs = [(k, l - h0) for k, l in errs]
    text, hdr_n = build(name, body, desc, "error", errs)
    open(tmp, "w").write(text)
    t0 = time.time()
    r = subprocess.run([os.path.join(root, "tools/sil.sh"), tmp], capture_output=True, text=True).stdout
    out = open(tmp[:-4] + ".out").read()
    errs2 = parse(out, hdr_n)
    want = [(k, l + hdr_n) for k, l in errs]
    print(r.strip().split("\n")[0], "| errors", errs2, "| match" if errs2 == want else "| MISMATCH %s" % want)
if __name__ == "__main__":
    spec = runpy.run_path(sys.argv[1])
    for name in (sys.argv[2:] or list(spec["FIX"])):
        body, desc, expect = spec["FIX"][name]
        run(name, body, desc, expect)
